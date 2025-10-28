#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
AudioPluginAudioProcessorEditor::AudioPluginAudioProcessorEditor (AudioPluginAudioProcessor& p, APVTS& parametersRef)
    : AudioProcessorEditor (&p), processorRef (p), apvts (parametersRef)
{
    // === Sliders and Labels ===
    for (const auto& id : sliderIDs)
    {
        auto slider = std::make_unique<juce::Slider>();
        slider->setSliderStyle(juce::Slider::RotaryVerticalDrag);
        slider->setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);
        addAndMakeVisible(*slider);

        auto label = std::make_unique<juce::Label>();
        label->setText(id, juce::dontSendNotification);
        label->setJustificationType(juce::Justification::centredTop);
        label->attachToComponent(slider.get(), false); // attaches above/below based on style
        addAndMakeVisible(*label);

        sliderLabels.push_back(std::move(label));
        sliderAttachments.push_back(std::make_unique<SliderAttachment>(apvts, id, *slider));
        sliders.push_back(std::move(slider));
    }

    // === Toggle Buttons ===
    for (const auto& id : toggleIDs)
    {
        auto button = std::make_unique<juce::ToggleButton>(id);
        addAndMakeVisible(*button);
        toggleAttachments.push_back(std::make_unique<ButtonAttachment>(apvts, id, *button));
        toggleButtons.push_back(std::move(button));
    }

    // === Combo Boxes ===
    for (const auto& [id, choices] : comboInfo)
    {
        auto combo = std::make_unique<juce::ComboBox>();
        combo->addItemList(choices, 1);
        addAndMakeVisible(*combo);
        comboAttachments.push_back(std::make_unique<ComboBoxAttachment>(apvts, id, *combo));
        comboBoxes.push_back(std::move(combo));
    }

    // === Visualizer Component ===
    addAndMakeVisible(visualizer);

    // === Initial Size ===
    setSize(1000, 600);
}

AudioPluginAudioProcessorEditor::~AudioPluginAudioProcessorEditor()
{
}

//==============================================================================
void AudioPluginAudioProcessorEditor::paint (juce::Graphics& g)
{
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));

}

void AudioPluginAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced(10); // Add margin around the whole UI

    area.removeFromTop(60);
    // === SLIDER SECTION ===
    const int sliderHeight = 180;
    auto sliderArea = area.removeFromTop(sliderHeight);

    if (!sliders.empty())
    {
        auto sliderWidth = sliderArea.getWidth() / static_cast<int>(sliders.size());
        for (auto& slider : sliders)
            slider->setBounds(sliderArea.removeFromLeft(sliderWidth).reduced(5));
    }

    // === TOGGLE + COMBO SECTION ===
    const int controlHeight = 50;
    auto controlArea = area.removeFromTop(controlHeight);

    int totalControls = static_cast<int>(toggleButtons.size() + comboBoxes.size());
    if (totalControls > 0)
    {
        auto controlWidth = controlArea.getWidth() / totalControls;

        for (auto& toggle : toggleButtons)
            toggle->setBounds(controlArea.removeFromLeft(controlWidth).reduced(5));

        for (auto& combo : comboBoxes)
            combo->setBounds(controlArea.removeFromLeft(controlWidth).reduced(5));
    }

    // === VISUALIZER SECTION ===
    visualizer.setBounds(area); // Use all remaining space
}
