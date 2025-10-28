#pragma once

#include "PluginProcessor.h"
#include "AnalyzerComponent.h"

using APVTS = juce::AudioProcessorValueTreeState;
using Attachment = juce::AudioProcessorValueTreeState::SliderAttachment;


//==============================================================================
class AudioPluginAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:

    explicit AudioPluginAudioProcessorEditor (AudioPluginAudioProcessor&);
    ~AudioPluginAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;

private:

    AnalyzerComponent analyzer;
    AudioPluginAudioProcessor& processor;

    juce::Slider cutoffSlider, qSlider, rippleSlider, gainSlider;
    juce::ComboBox filterTypeBox;

    std::unique_ptr<Attachment> cutoffAttachment;
    std::unique_ptr<Attachment> qAttachment;
    std::unique_ptr<Attachment> rippleAttachment;
    std::unique_ptr<Attachment> gainAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> filterTypeAttachment;

    juce::Label cutoffLabel, qLabel, rippleLabel, filterTypeLabel, gainLabel;



    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AudioPluginAudioProcessorEditor)
};
