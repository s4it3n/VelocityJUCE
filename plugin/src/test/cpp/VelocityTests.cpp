#include <catch2/catch_test_macros.hpp>
#include <PluginProcessor.h>
#include <BinaryData.h>
#include <velocity/velocity.h>

class CustomTestComponent : public vj::VelocityComponent
{
public:
    void parse (const juce::XmlElement* element,
                juce::AudioProcessorValueTreeState& vts,
                juce::Component& parent) override
    {
        juce::ignoreUnused (vts);
        component.setBounds (vj::XmlHelpers::parseBounds (element, { 0, 0, 50, 50 }));
        parent.addAndMakeVisible (component);
    }

    juce::Component* getJuceComponent() override { return &component; }

private:
    juce::Component component;
};

REGISTER_VELOCITY_COMPONENT (CustomTestComponent, "CustomTestTag")

TEST_CASE ("VelocityCore XML Parsing and Factory", "[velocity]")
{
    juce::ScopedJuceInitialiser_GUI guiInit;

    PluginProcessor plugin;
    juce::Component dummyParent;
    vj::VelocityLayout velocityLayout (dummyParent, plugin.apvts);

    juce::String xmlTest = R"(
        <Window width="500" height="300" background="101010">
            <Layout>
                <Knob parameterId="gain" label="Gain" x="10" y="10" width="80" height="80" />
                <Button id="testBtn" text="Click Me" x="100" y="10" width="100" height="30" />
                <Label text="Header" x="210" y="10" width="100" height="30" />
                <ComboBox options="A,B,C" x="320" y="10" width="100" height="30" />
                <Panel title="Box" x="10" y="100" width="200" height="150" background="202020">
                    <CustomTestTag x="10" y="10" width="50" height="50" />
                </Panel>
            </Layout>
        </Window>
    )";

    REQUIRE (velocityLayout.loadFromString (xmlTest) == true);
    REQUIRE (dummyParent.getWidth() == 500);
    REQUIRE (dummyParent.getHeight() == 300);

    auto* btn = velocityLayout.findComponentById ("testBtn");
    REQUIRE (btn != nullptr);
}

TEST_CASE ("Production layout XML parses from BinaryData", "[velocity]")
{
    juce::ScopedJuceInitialiser_GUI guiInit;

    PluginProcessor plugin;
    juce::Component dummyParent;
    vj::VelocityLayout velocityLayout (dummyParent, plugin.apvts);

    const juce::String xml = juce::String::createStringFromData (BinaryData::layout_xml,
                                                                   BinaryData::layout_xmlSize);

    REQUIRE (velocityLayout.loadFromString (xml));
    REQUIRE (dummyParent.getWidth() == 800);
    REQUIRE (dummyParent.getHeight() == 540);
    REQUIRE (velocityLayout.findComponentById ("inspectButton") != nullptr);
}
