#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

namespace vj
{

    namespace MediaResources
    {
        /** Load a drawable from plugin/src/main/res/media/ (disk in debug, BinaryData in release). */
        std::unique_ptr<juce::Drawable> loadDrawable (const juce::String& filename);

        #if JUCE_DEBUG
        /** Resolve plugin/src/main/res/media/<filename> on disk for debug hot-reload. */
        juce::File findMediaFileOnDisk (const juce::String& filename);

        /** Resolve plugin/src/main/res/media/ for watching all assets. */
        juce::File findMediaDirectory();
        #endif

        /** Rasterize a drawable to an image (e.g. for window icons). */
        juce::Image createImageFromDrawable (const juce::Drawable& drawable, int size);

        /** Load logo.png as a raster image sized for window/taskbar icons. */
        juce::Image loadAppLogoImage (int size = 32);

        /** Apply logo to a DocumentWindow and its native peer (taskbar icon on Windows). */
        void applyToWindow (juce::Component& windowComponent);

        /** Apply logo to a component, retrying until its native peer exists. */
        void applyToWindowWithRetry (juce::Component& windowComponent);

        /** Load the default app logo (media/logo.png). */
        inline std::unique_ptr<juce::Drawable> loadAppLogo()
        {
            return loadDrawable ("logo.png");
        }

        inline juce::Image createAppLogoImage (int size = 256)
        {
            return loadAppLogoImage (size);
        }
    }

}
