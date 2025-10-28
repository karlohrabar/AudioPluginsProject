#pragma once

#include "PluginProcessor.h"
#include "WaveformVisualizer.h"

using APVTS = juce::AudioProcessorValueTreeState;
//==============================================================================
class AudioPluginAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    AudioPluginAudioProcessorEditor (AudioPluginAudioProcessor&, APVTS&);
    ~AudioPluginAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;

    WaveformVisualizer visualizer;

private:
    // This reference is provided as a quick way for your editor to
    // access the processor object that created it.
    AudioPluginAudioProcessor& processorRef;
    APVTS& apvts;



    std::vector<std::unique_ptr<juce::Label>> sliderLabels;

    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ButtonAttachment = juce::AudioProcessorValueTreeState::ButtonAttachment;
    using ComboBoxAttachment = juce::AudioProcessorValueTreeState::ComboBoxAttachment;

    std::vector<std::unique_ptr<juce::Slider>> sliders;
    std::vector<std::unique_ptr<SliderAttachment>> sliderAttachments;
    std::vector<juce::String> sliderIDs {
        "ratio", "threshold", "kneewidth", "attack", "release", "outputGain"
    };

    std::vector<std::unique_ptr<juce::ToggleButton>> toggleButtons;
    std::vector<std::unique_ptr<ButtonAttachment>> toggleAttachments;
    std::vector<juce::String> toggleIDs {
        "hardLimitGate", "softKnee"
    };

    std::vector<std::unique_ptr<juce::ComboBox>> comboBoxes;
    std::vector<std::unique_ptr<ComboBoxAttachment>> comboAttachments;
    std::vector<std::pair<juce::String, juce::StringArray>> comboInfo {
            { "processorType", juce::StringArray{"Compressor", "Downward Expander"} },
            { "detectionType", juce::StringArray{"Peak", "MS", "RMS"} }
    };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AudioPluginAudioProcessorEditor)
};
