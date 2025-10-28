#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <juce_dsp/juce_dsp.h>

//==============================================================================
AudioPluginAudioProcessorEditor::AudioPluginAudioProcessorEditor (AudioPluginAudioProcessor& p)
    : AudioProcessorEditor (&p), processor (p) {

    addAndMakeVisible(analyzer);
    processor.setAnalyzerReference(&analyzer);

    setSize(1000, 400);

    auto& apvts = processor.getParameters();

    // Cutoff slider and label
    addAndMakeVisible(cutoffSlider);
    cutoffSlider.setSliderStyle(juce::Slider::LinearHorizontal);
    cutoffSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);
    cutoffAttachment = std::make_unique<Attachment>(apvts, "cutoff", cutoffSlider);
    cutoffLabel.setText("Cutoff", juce::dontSendNotification);
    cutoffLabel.setJustificationType(juce::Justification::centredTop);
    addAndMakeVisible(cutoffLabel);

    // Q slider and label
    addAndMakeVisible(qSlider);
    qSlider.setSliderStyle(juce::Slider::LinearHorizontal);
    qSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);
    qAttachment = std::make_unique<Attachment>(apvts, "q", qSlider);
    qLabel.setText("Q", juce::dontSendNotification);
    qLabel.setJustificationType(juce::Justification::centredTop);
    addAndMakeVisible(qLabel);

    // Ripple slider and label
    addAndMakeVisible(rippleSlider);
    rippleSlider.setSliderStyle(juce::Slider::LinearHorizontal);
    rippleSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);
    rippleAttachment = std::make_unique<Attachment>(apvts, "ripple", rippleSlider);
    rippleLabel.setText("Ripple", juce::dontSendNotification);
    rippleLabel.setJustificationType(juce::Justification::centredTop);
    addAndMakeVisible(rippleLabel);

    // Filter type combo box
    addAndMakeVisible(filterTypeBox);
    filterTypeBox.addItemList({ "buttLPF", "buttHPF", "buttBPF", "buttBSF",
                                "chebyLPF", "chebyHPF", "chebyBPF", "chebyBSF", "parametricEQ" }, 1);
    filterTypeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
        apvts, "filterType", filterTypeBox);
    // Add a label if you want for filterType
    filterTypeLabel.setText("Filter Type", juce::dontSendNotification);
    filterTypeLabel.setJustificationType(juce::Justification::centredTop);
    addAndMakeVisible(filterTypeLabel);

    // *** GAIN slider and label ***
    addAndMakeVisible(gainSlider);
    gainSlider.setSliderStyle(juce::Slider::LinearHorizontal);
    gainSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);
    gainAttachment = std::make_unique<Attachment>(apvts, "gain", gainSlider);
    gainLabel.setText("Gain", juce::dontSendNotification);
    gainLabel.setJustificationType(juce::Justification::centredTop);
    addAndMakeVisible(gainLabel);


}

AudioPluginAudioProcessorEditor::~AudioPluginAudioProcessorEditor()
{

}

//==============================================================================
void AudioPluginAudioProcessorEditor::paint (juce::Graphics& g)
{

    g.fillAll(juce::Colours::black);

    g.setColour(juce::Colours::darkgrey);
    g.drawRect(getLocalBounds());
}

void AudioPluginAudioProcessorEditor::resized() {
    const int margin = 10;
    const int sliderHeight = 40;
    const int sliderWidth = 130;
    const int labelHeight = 20;
    const int top = 10;

    // Position labels above sliders:
    cutoffLabel.setBounds(margin, top, sliderWidth, labelHeight);
    cutoffSlider.setBounds(margin, top + labelHeight, sliderWidth, sliderHeight);

    qLabel.setBounds(margin + 140, top, sliderWidth, labelHeight);
    qSlider.setBounds(margin + 140, top + labelHeight, sliderWidth, sliderHeight);

    rippleLabel.setBounds(margin + 280, top, sliderWidth, labelHeight);
    rippleSlider.setBounds(margin + 280, top + labelHeight, sliderWidth, sliderHeight);

    gainLabel.setBounds(margin + 420, top, sliderWidth, labelHeight);
    gainSlider.setBounds(margin + 420, top + labelHeight, sliderWidth, sliderHeight);

    filterTypeLabel.setBounds(margin + 560, top, 100, labelHeight);
    filterTypeBox.setBounds(margin + 560, top + labelHeight, 150, sliderHeight);

    // Analyzer below sliders:
    const int analyzerTop = top + labelHeight + sliderHeight + margin;
    analyzer.setBounds(margin, analyzerTop, getWidth() - 2 * margin, getHeight() - analyzerTop - margin);
}

