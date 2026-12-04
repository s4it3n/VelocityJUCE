#include "MediaResources.h"
#include <BinaryData.h>

namespace vj
{

    namespace MediaResources
    {
        static juce::String fileNameOnly (juce::String path)
        {
            path = path.replaceCharacter ('\\', '/');
            return path.fromLastOccurrenceOf ("/", false, false);
        }

        static juce::String toResourceSymbol (juce::String relativePath)
        {
            return relativePath.replaceCharacter ('/', '_')
                               .replaceCharacter ('.', '_')
                               .replaceCharacter ('-', '_');
        }

        static juce::StringArray buildCandidateSymbols (juce::String filename)
        {
            juce::StringArray symbols;

            if (! filename.startsWith ("media/"))
                symbols.add (toResourceSymbol ("media/" + filename));

            symbols.add (toResourceSymbol (filename));

            const juce::String basename = fileNameOnly (filename);
            symbols.add (toResourceSymbol ("media/" + basename));
            symbols.add (toResourceSymbol (basename));

            symbols.removeDuplicates (false);
            return symbols;
        }

        #if JUCE_DEBUG
        juce::File findMediaDirectory()
        {
            const juce::String relativePath = "plugin/src/main/res/media";

            juce::Array<juce::File> candidates;
            candidates.add (juce::File::getCurrentWorkingDirectory().getChildFile (relativePath));

            if (auto exeDir = juce::File::getSpecialLocation (juce::File::currentExecutableFile).getParentDirectory();
                exeDir.exists())
            {
                auto dir = exeDir;

                for (int depth = 0; depth < 8; ++depth)
                {
                    candidates.add (dir.getChildFile (relativePath));

                    if (dir.getChildFile ("CMakeLists.txt").existsAsFile())
                        break;

                    dir = dir.getParentDirectory();
                }
            }

            for (auto& candidate : candidates)
            {
                if (candidate.isDirectory())
                    return candidate;
            }

            return {};
        }

        juce::File findMediaFileOnDisk (const juce::String& filename)
        {
            const juce::String basename = fileNameOnly (filename);
            const auto mediaDir = findMediaDirectory();

            if (! mediaDir.isDirectory())
                return {};

            const auto file = mediaDir.getChildFile (basename);
            return file.existsAsFile() ? file : juce::File{};
        }

        static std::unique_ptr<juce::Drawable> loadDrawableFromFile (const juce::File& file)
        {
            if (auto image = juce::ImageFileFormat::loadFrom (file); image.isValid())
            {
                auto drawableImage = std::make_unique<juce::DrawableImage>();
                drawableImage->setImage (image);
                return drawableImage;
            }

            const juce::String asText = file.loadFileAsString();

            if (asText.trimStart().startsWithChar ('<'))
                return juce::Drawable::createFromSVGString (asText);

            return nullptr;
        }
        #endif

        static const void* findResourceData (const juce::String& filename, int& sizeOut)
        {
            for (const auto& symbol : buildCandidateSymbols (filename))
            {
                if (const char* data = BinaryData::getNamedResource (symbol.toRawUTF8(), sizeOut))
                    return data;
            }

            for (int i = 0; i < BinaryData::namedResourceListSize; ++i)
            {
                const juce::String resourceName (BinaryData::namedResourceList[i]);

                if (! resourceName.containsIgnoreCase ("logo"))
                    continue;

                if (const char* data = BinaryData::getNamedResource (resourceName.toRawUTF8(), sizeOut))
                    return data;
            }

            sizeOut = 0;
            return nullptr;
        }

        std::unique_ptr<juce::Drawable> loadDrawable (const juce::String& filename)
        {
            #if JUCE_DEBUG
            if (const auto mediaFile = findMediaFileOnDisk (filename); mediaFile.existsAsFile())
            {
                if (auto drawable = loadDrawableFromFile (mediaFile))
                    return drawable;
            }
            #endif

            int size = 0;

            if (const void* data = findResourceData (filename, size))
            {
                const juce::String asText = juce::String::createStringFromData (data, size);

                if (asText.trimStart().startsWithChar ('<'))
                    return juce::Drawable::createFromSVGString (asText);

                if (auto image = juce::ImageFileFormat::loadFrom (data, (size_t) size); image.isValid())
                {
                    auto drawableImage = std::make_unique<juce::DrawableImage>();
                    drawableImage->setImage (image);
                    return drawableImage;
                }
            }

            juce::Logger::writeToLog ("Velocity Warning: Media resource not found: " + filename);
            return nullptr;
        }

        juce::Image createImageFromDrawable (const juce::Drawable& drawable, int size)
        {
            juce::Image image (juce::Image::ARGB, size, size, true);
            juce::Graphics graphics (image);
            graphics.fillAll (juce::Colours::transparentBlack);

            drawable.drawWithin (graphics,
                                 juce::Rectangle<float> ((float) size, (float) size),
                                 juce::RectanglePlacement::centred,
                                 1.0f);

            return image;
        }

        static juce::Image loadLogoImageFromBinaryData (int size)
        {
            int dataSize = 0;

            if (const void* data = findResourceData ("logo.png", dataSize))
            {
                if (auto image = juce::ImageFileFormat::loadFrom (data, (size_t) dataSize); image.isValid())
                    return image.rescaled (size, size, juce::Graphics::highResamplingQuality);
            }

            return {};
        }

        juce::Image loadAppLogoImage (int size)
        {
            #if JUCE_DEBUG
            if (const auto mediaFile = findMediaFileOnDisk ("logo.png"); mediaFile.existsAsFile())
            {
                if (auto image = juce::ImageFileFormat::loadFrom (mediaFile); image.isValid())
                    return image.rescaled (size, size, juce::Graphics::highResamplingQuality);
            }
            #endif

            if (auto drawable = loadDrawable ("logo.png"))
                return createImageFromDrawable (*drawable, size);

            return loadLogoImageFromBinaryData (size);
        }

        void applyToWindow (juce::Component& windowComponent)
        {
            const juce::Image iconSmall = loadAppLogoImage (32);
            const juce::Image iconLarge = loadAppLogoImage (256);

            if (! iconSmall.isValid() && ! iconLarge.isValid())
                return;

            const juce::Image titleBarIcon = iconLarge.isValid() ? iconLarge : iconSmall;
            const juce::Image nativeIcon = iconSmall.isValid() ? iconSmall : iconLarge;

            if (auto* documentWindow = dynamic_cast<juce::DocumentWindow*> (&windowComponent))
                documentWindow->setIcon (titleBarIcon);

            if (auto* peer = windowComponent.getPeer())
                peer->setIcon (nativeIcon);
        }

        void applyToWindowWithRetry (juce::Component& windowComponent)
        {
            applyToWindow (windowComponent);

            juce::Component::SafePointer<juce::Component> safeComponent (&windowComponent);

            for (int delayMs : { 50, 150, 400, 1000 })
            {
                juce::Timer::callAfterDelay (delayMs, [safeComponent]()
                {
                    if (safeComponent != nullptr)
                        applyToWindow (*safeComponent);
                });
            }
        }
    }

}
