#include "PluginProcessor.h"

#include <sys/stat.h>

#include "PluginEditor.h"


//==============================================================================
AudioPluginAudioProcessor::AudioPluginAudioProcessor()
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                      ), parameters(*this, nullptr, "Parameters", createParameterLayout())
{
}

AudioPluginAudioProcessor::~AudioPluginAudioProcessor()
{
}

//==============================================================================
const juce::String AudioPluginAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool AudioPluginAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool AudioPluginAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool AudioPluginAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double AudioPluginAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int AudioPluginAudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int AudioPluginAudioProcessor::getCurrentProgram()
{
    return 0;
}

void AudioPluginAudioProcessor::setCurrentProgram (int index)
{
    juce::ignoreUnused (index);
}

const juce::String AudioPluginAudioProcessor::getProgramName (int index)
{
    juce::ignoreUnused (index);
    return {};
}

void AudioPluginAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
    juce::ignoreUnused (index, newName);
}

//==============================================================================
void AudioPluginAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{

    processor.reset(sampleRate);

}

void AudioPluginAudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

bool AudioPluginAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    // This is the place where you check if the layout is supported.
    // In this template code we only support mono or stereo.
    // Some plugin hosts, such as certain GarageBand versions, will only
    // load plugins that support stereo bus layouts.
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    // This checks if the input layout matches the output layout
   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}

void AudioPluginAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer,
                                              juce::MidiBuffer& midiMessages)
{

    juce::ScopedNoDenormals noDenormals;

    const int numChannels = buffer.getNumChannels();
    const int numSamples = buffer.getNumSamples();


    bool bypass = *parameters.getRawParameterValue("bypass");

    if (bypass == true) {
        return;
    }

    float currentRatio = *parameters.getRawParameterValue("ratio");
    float currentThreshold = *parameters.getRawParameterValue("threshold");
    float currentKneeWidth = *parameters.getRawParameterValue("kneewidth");
    float currentAttack = *parameters.getRawParameterValue("attack");
    float currentRelease = *parameters.getRawParameterValue("release");
    float currentOutputGain = *parameters.getRawParameterValue("outputGain");
    bool currentHardLimit = *parameters.getRawParameterValue("hardLimitGate");
    bool softKnee = *parameters.getRawParameterValue("softKnee");
    int processorType = *parameters.getRawParameterValue("processorType");
    int detectionType = *parameters.getRawParameterValue("detectionType");



    auto params = processor.getParameters();
    params.ratio = currentRatio;
    params.threshold_dB = currentThreshold;
    params.kneeWidth_dB = currentKneeWidth;
    params.attackTime_mSec = currentAttack;
    params.releaseTime_mSec = currentRelease;
    params.outputGain_dB = currentOutputGain;
    params.hardLimitGate = currentHardLimit > 0.5f;
    params.softKnee = softKnee > 0.5f;

    if (processorType == 0)
        params.calculation = dynamicsProcessorType::kCompressor;
    else
        params.calculation = dynamicsProcessorType::kDownwardExpander;

    processor.setParameters(params);

    auto& detector = processor.getAudioDetector();
    auto detParams = detector.getParameters();
    detParams.detectMode = static_cast<unsigned int>(detectionType);
    detParams.detect_dB = false;
    detParams.clampToUnityMax = true;
    detector.setParameters(detParams);

    for (int i = 0; i < numSamples; i++) {

        float inputSum = 0.0f;
        for (int ch = 0; ch < numChannels; ++ch)
            inputSum += std::abs(buffer.getReadPointer(ch)[i]);
        float inputSample = inputSum / static_cast<float>(numChannels);

        auto env = static_cast<float>(processor.getAudioDetector().processAudioSample(inputSample));

        double detect_dB = (env <= 0.0f ? -96.0 : 20.0 * std::log10(env));

        double gr = processor.computeGain(detect_dB);
        double makeup = std::pow(10.0, params.outputGain_dB * 0.05);
        float gain = float(std::clamp(gr * makeup, 0.0, 10.0));

        for (int ch = 0; ch < numChannels; ++ch)
        {

            float *out = buffer.getWritePointer(ch);
            float x = out[i] * gain;
            out[i] = juce::jlimit(-1.0f, 1.0f ,x);

        }

    }

    if (auto* ed = dynamic_cast<AudioPluginAudioProcessorEditor*>(getActiveEditor()))
    {
        auto* channelData = buffer.getReadPointer(0); // or averaged stereo
        for (int i = 0; i < buffer.getNumSamples(); ++i)
            ed->visualizer.pushSample(channelData[i]);
    }

}

//==============================================================================
bool AudioPluginAudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* AudioPluginAudioProcessor::createEditor()
{
    return new AudioPluginAudioProcessorEditor (*this, getAPVTS() );
}

//==============================================================================
void AudioPluginAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    // You should use this method to store your parameters in the memory block.
    // You could do that either as raw data, or use the XML or ValueTree classes
    // as intermediaries to make it easy to save and load complex data.
    juce::ignoreUnused (destData);
}

void AudioPluginAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    // You should use this method to restore your parameters from this memory block,
    // whose contents will have been created by the getStateInformation() call.
    juce::ignoreUnused (data, sizeInBytes);
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new AudioPluginAudioProcessor();
}

juce::AudioProcessorValueTreeState::ParameterLayout AudioPluginAudioProcessor::createParameterLayout() {
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    params.push_back(std::make_unique<juce::AudioParameterFloat>("ratio",
        "Ratio", juce::NormalisableRange<float>(0.1f, 50.0f, 0.1), 1.f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>("threshold", "Threshold (db)",
        juce::NormalisableRange<float>(-60.0f, 0.0f, 0.1), 0.0f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>("kneewidth", "Knee width(db)",
        juce::NormalisableRange<float>(0.0f, 20.0f, 0.1), 0.0f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>("attack", "Attack time (ms)",
        juce::NormalisableRange<float>(0.01f, 200.0f, 0.1), 1.0f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>("release", "Release time (ms)",
        juce::NormalisableRange<float>(1.0f, 2000.0f, 0.1), 1.0f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>("outputGain", "Output gain (db)",
        juce::NormalisableRange<float>(-24.0f, 24.0f, 0.1f), 0.0f));

    params.push_back(std::make_unique<juce::AudioParameterBool>("hardLimitGate", "Enable hard limiting", false));

    params.push_back(std::make_unique<juce::AudioParameterBool>("softKnee", "Enable soft knee", true));

    params.push_back(std::make_unique<juce::AudioParameterChoice>("processorType", "Processor type",
        juce::StringArray{"Compressor",
        "Downward Expander"}, 0));

    params.push_back(std::make_unique<juce::AudioParameterChoice>("detectionType", "Detection type",
        juce::StringArray{"Peak", "MS", "RMS"}, 2));

    params.push_back(std::make_unique<juce::AudioParameterBool>("bypass", "Bypass", false));

    return {params.begin(), params.end()};
}

juce::AudioProcessorValueTreeState & AudioPluginAudioProcessor::getAPVTS() {
    return parameters;
}
