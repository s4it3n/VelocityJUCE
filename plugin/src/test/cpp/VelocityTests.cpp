#include <catch2/catch_test_macros.hpp>
#include <PluginProcessor.h>
#include <BinaryData.h>
#include <velocity/velocity.h>

class CustomTestComponent final : public vj::VelocityComponent
{
public:
    void parse (const juce::XmlElement* element,
                vj::LayoutContext& context,
                juce::Component& parent) override
    {
        juce::ignoreUnused (context);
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
            <Theme primary="3574f0" text="dfe1e5" cornerRadius="6"/>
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

    REQUIRE (velocityLayout.loadFromString (xmlTest));
    REQUIRE (dummyParent.getWidth() == 500);
    REQUIRE (dummyParent.getHeight() == 300);
    REQUIRE (velocityLayout.findComponentById ("testBtn") != nullptr);
}

TEST_CASE ("FlexPanel layout parses and builds", "[velocity]")
{
    juce::ScopedJuceInitialiser_GUI guiInit;

    PluginProcessor plugin;
    juce::Component dummyParent;
    vj::VelocityLayout velocityLayout (dummyParent, plugin.apvts);

    juce::String xmlTest = R"(
        <Window width="400" height="120" background="101010">
            <Layout>
                <FlexPanel layout="flex" flexDirection="row" justifyContent="spaceBetween"
                           alignItems="center" padding="8" gap="8" x="0" y="0" width="400" height="80">
                    <Label text="Left" flexGrow="1" />
                    <Button id="flexBtn" text="Action" flexGrow="0" />
                </FlexPanel>
            </Layout>
        </Window>
    )";

    REQUIRE (velocityLayout.loadFromString (xmlTest));
    REQUIRE (velocityLayout.findComponentById ("flexBtn") != nullptr);
}

TEST_CASE ("Missing parameterId logs warning without crashing", "[velocity]")
{
    juce::ScopedJuceInitialiser_GUI guiInit;

    PluginProcessor plugin;
    juce::Component dummyParent;
    vj::VelocityLayout velocityLayout (dummyParent, plugin.apvts);

    juce::String xmlTest = R"(
        <Window width="300" height="120" background="101010">
            <Layout>
                <Knob parameterId="doesNotExist" x="10" y="10" width="80" height="80" />
            </Layout>
        </Window>
    )";

    REQUIRE (velocityLayout.loadFromString (xmlTest));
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
