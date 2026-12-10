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

class MiniLabel final : public vj::Widget<juce::Label>
{
protected:
    void setup (const juce::XmlElement& element, vj::LayoutContext&) override
    {
        view.setText (element.getStringAttribute ("text"), juce::dontSendNotification);
    }
};

REGISTER_VELOCITY_COMPONENT (MiniLabel, "MiniLabel")

TEST_CASE ("vj::Widget fills bounds and id from XML", "[velocity]")
{
    juce::ScopedJuceInitialiser_GUI guiInit;

    PluginProcessor plugin;
    juce::Component dummyParent;
    vj::VelocityLayout velocityLayout (dummyParent, plugin.apvts);

    REQUIRE (velocityLayout.loadFromString (R"(
        <Window width="200" height="80">
            <Layout>
                <MiniLabel id="mini" text="Hi" x="10" y="10" width="80" height="20" />
            </Layout>
        </Window>
    )"));

    auto* mini = velocityLayout.findComponentById ("mini");
    REQUIRE (mini != nullptr);
    REQUIRE (mini->getX() == 10);
    REQUIRE (mini->getWidth() == 80);
}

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
    REQUIRE (velocityLayout.getLastError().isEmpty());
}

TEST_CASE ("Theme element applies LookAndFeel colours", "[velocity]")
{
    juce::ScopedJuceInitialiser_GUI guiInit;

    PluginProcessor plugin;
    juce::Component dummyParent;
    vj::VelocityLookAndFeel lookAndFeel;
    vj::VelocityLayout velocityLayout (dummyParent, plugin.apvts, &lookAndFeel);

    juce::String xmlTest = R"(
        <Window width="200" height="100" background="112233">
            <Theme primary="aabbcc" text="ddeeff" panel="010203" cornerRadius="9"/>
            <Layout>
                <Label text="Hi" x="0" y="0" width="80" height="20" />
            </Layout>
        </Window>
    )";

    REQUIRE (velocityLayout.loadFromString (xmlTest));
    REQUIRE (lookAndFeel.getThemeConfig().primary == juce::Colour::fromString ("ffaabbcc"));
    REQUIRE (lookAndFeel.getThemeConfig().text == juce::Colour::fromString ("ffddeeff"));
    REQUIRE (lookAndFeel.getThemeConfig().panel == juce::Colour::fromString ("ff010203"));
    REQUIRE (lookAndFeel.getThemeConfig().cornerRadius == 9.0f);
}

TEST_CASE ("Image src parses and is findable by id", "[velocity]")
{
    juce::ScopedJuceInitialiser_GUI guiInit;

    PluginProcessor plugin;
    juce::Component dummyParent;
    vj::VelocityLayout velocityLayout (dummyParent, plugin.apvts);

    juce::String xmlTest = R"(
        <Window width="200" height="100">
            <Layout>
                <Image id="logo" src="logo.png" x="8" y="8" width="32" height="32" />
            </Layout>
        </Window>
    )";

    REQUIRE (velocityLayout.loadFromString (xmlTest));
    REQUIRE (velocityLayout.findComponentById ("logo") != nullptr);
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

TEST_CASE ("ToggleButton creates a juce::ToggleButton", "[velocity]")
{
    juce::ScopedJuceInitialiser_GUI guiInit;

    PluginProcessor plugin;
    juce::Component dummyParent;
    vj::VelocityLayout velocityLayout (dummyParent, plugin.apvts);

    juce::String xmlTest = R"(
        <Window width="200" height="80" background="101010">
            <Layout>
                <ToggleButton id="toggle" text="On" x="10" y="10" width="100" height="28"/>
            </Layout>
        </Window>
    )";

    REQUIRE (velocityLayout.loadFromString (xmlTest));

    auto* toggle = dynamic_cast<juce::ToggleButton*> (velocityLayout.findComponentById ("toggle"));
    REQUIRE (toggle != nullptr);
    REQUIRE (toggle->getButtonText() == "On");
}

TEST_CASE ("Window resizable attribute is parsed", "[velocity]")
{
    juce::ScopedJuceInitialiser_GUI guiInit;

    PluginProcessor plugin;
    juce::Component dummyParent;
    vj::VelocityLayout velocityLayout (dummyParent, plugin.apvts);

    REQUIRE (velocityLayout.loadFromString (R"(
        <Window width="400" height="200" resizable="false" background="101010">
            <Layout/>
        </Window>
    )"));
    REQUIRE_FALSE (velocityLayout.isWindowResizable());

    REQUIRE (velocityLayout.loadFromString (R"(
        <Window width="400" height="200" resize="true" background="101010">
            <Layout/>
        </Window>
    )"));
    REQUIRE (velocityLayout.isWindowResizable());
}

TEST_CASE ("debugOnly attribute is recognized", "[velocity]")
{
    auto xml = juce::XmlDocument::parse (R"(<Switch debugOnly="true" text="Inspector"/>)");
    REQUIRE (xml != nullptr);
    REQUIRE (vj::XmlHelpers::isDebugOnly (*xml));
    REQUIRE (vj::XmlHelpers::shouldInclude (*xml, true));
    REQUIRE_FALSE (vj::XmlHelpers::shouldInclude (*xml, false));
}

TEST_CASE ("debugOnly chrome is omitted for VST3 wrapper", "[velocity]")
{
    juce::ScopedJuceInitialiser_GUI guiInit;

    juce::AudioProcessor::setTypeOfNextNewPlugin (juce::AudioProcessor::wrapperType_VST3);
    PluginProcessor plugin;
    juce::AudioProcessor::setTypeOfNextNewPlugin (juce::AudioProcessor::wrapperType_Undefined);

    REQUIRE (plugin.wrapperType == juce::AudioProcessor::wrapperType_VST3);

    juce::Component dummyParent;
    vj::VelocityLayout velocityLayout (dummyParent, plugin.apvts);

    juce::String xmlTest = R"(
        <Window width="400" height="120" background="101010">
            <Layout>
                <FlexPanel id="header" debugOnly="true" flexDirection="row"
                           x="0" y="0" width="400" height="48">
                    <Label id="title" text="Title" flexGrow="1"/>
                    <Switch id="inspectButton" text="Inspector" width="100" height="28"/>
                </FlexPanel>
                <Label id="body" text="Body" x="0" y="50" width="100" height="20"/>
            </Layout>
        </Window>
    )";

    REQUIRE (velocityLayout.loadFromString (xmlTest));
    REQUIRE (velocityLayout.findComponentById ("body") != nullptr);
    REQUIRE (velocityLayout.findComponentById ("header") == nullptr);
    REQUIRE (velocityLayout.findComponentById ("title") == nullptr);
    REQUIRE (velocityLayout.findComponentById ("inspectButton") == nullptr);
}

TEST_CASE ("Switch creates a pill toggle button", "[velocity]")
{
    juce::ScopedJuceInitialiser_GUI guiInit;

    PluginProcessor plugin;
    juce::Component dummyParent;
    vj::VelocityLayout velocityLayout (dummyParent, plugin.apvts);

    juce::String xmlTest = R"(
        <Window width="200" height="80" background="101010">
            <Layout>
                <Switch id="power" text="Power" x="10" y="10" width="120" height="28"/>
            </Layout>
        </Window>
    )";

    REQUIRE (velocityLayout.loadFromString (xmlTest));

    auto* power = dynamic_cast<vj::SwitchView*> (velocityLayout.findComponentById ("power"));
    REQUIRE (power != nullptr);
    REQUIRE (power->getClickingTogglesState());
    REQUIRE (power->getButtonText() == "Power");
}

TEST_CASE ("FlexPanel gap only spaces between children", "[velocity]")
{
    juce::ScopedJuceInitialiser_GUI guiInit;

    PluginProcessor plugin;
    juce::Component dummyParent;
    vj::VelocityLayout velocityLayout (dummyParent, plugin.apvts);

    juce::String xmlTest = R"(
        <Window width="200" height="80" background="101010">
            <Layout>
                <FlexPanel id="row" flexDirection="row" padding="0" gap="10"
                           x="0" y="0" width="200" height="80">
                    <Label id="left" text="L" width="95" height="40" flexGrow="0"/>
                    <Label id="right" text="R" width="95" height="40" flexGrow="0"/>
                </FlexPanel>
            </Layout>
        </Window>
    )";

    REQUIRE (velocityLayout.loadFromString (xmlTest));

    auto* left = velocityLayout.findComponentById ("left");
    auto* right = velocityLayout.findComponentById ("right");
    REQUIRE (left != nullptr);
    REQUIRE (right != nullptr);
    REQUIRE (left->getWidth() == 95);
    REQUIRE (right->getWidth() == 95);
    REQUIRE (right->getX() == 105);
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
    REQUIRE (velocityLayout.getLastError().isEmpty());
}

TEST_CASE ("Invalid XML reports an error and keeps previous layout", "[velocity]")
{
    juce::ScopedJuceInitialiser_GUI guiInit;

    PluginProcessor plugin;
    juce::Component dummyParent;
    vj::VelocityLayout velocityLayout (dummyParent, plugin.apvts);

    REQUIRE (velocityLayout.loadFromString (R"(
        <Window width="200" height="100">
            <Layout>
                <Button id="keepMe" text="Ok" x="0" y="0" width="80" height="24" />
            </Layout>
        </Window>
    )"));
    REQUIRE (velocityLayout.findComponentById ("keepMe") != nullptr);

    REQUIRE_FALSE (velocityLayout.loadFromString ("<Window><Layout><Button unterminated"));
    REQUIRE (velocityLayout.getLastError().isNotEmpty());
    REQUIRE (velocityLayout.findComponentById ("keepMe") != nullptr);
}

TEST_CASE ("relayout scales top-level bounds with parent size", "[velocity]")
{
    juce::ScopedJuceInitialiser_GUI guiInit;

    PluginProcessor plugin;
    juce::Component dummyParent;
    vj::VelocityLayout velocityLayout (dummyParent, plugin.apvts);

    REQUIRE (velocityLayout.loadFromString (R"(
        <Window width="400" height="200">
            <Layout>
                <Panel id="box" x="0" y="0" width="400" height="200" />
            </Layout>
        </Window>
    )"));

    REQUIRE (velocityLayout.getDesignWidth() == 400);
    REQUIRE (velocityLayout.getDesignHeight() == 200);

    dummyParent.setSize (800, 400);
    velocityLayout.relayout();

    auto* box = velocityLayout.findComponentById ("box");
    REQUIRE (box != nullptr);
    REQUIRE (box->getWidth() == 800);
    REQUIRE (box->getHeight() == 400);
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
    REQUIRE (dummyParent.getWidth() == 960);
    REQUIRE (dummyParent.getHeight() == 600);
    REQUIRE (velocityLayout.findComponentById ("outputMeter") != nullptr);
    REQUIRE (velocityLayout.findComponentById ("inspectButton") == nullptr);
    REQUIRE (velocityLayout.findComponentById ("header") == nullptr);
}
