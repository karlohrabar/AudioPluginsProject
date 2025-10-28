#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "Biquad.h"
#include "DspFilters/Dsp.h"
#include <juce_dsp/juce_dsp.h>

#include "AnalyzerComponent.h"


using APVTS = juce::AudioProcessorValueTreeState;

//==============================================================================
class AudioPluginAudioProcessor final : public juce::AudioProcessor
{
public:
    //==============================================================================
    AudioPluginAudioProcessor();
    ~AudioPluginAudioProcessor() override;

    //==============================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;


    //==============================================================================
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    //==============================================================================
    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    //==============================================================================
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    //==============================================================================
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    APVTS& getParameters();


    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    void pushNextAudioBlockForAnalyser(const juce::AudioBuffer<float>& buffer);
    void getAnalyserAudioBlock(juce::AudioBuffer<float>& destBuffer);

    void setAnalyzerReference(AnalyzerComponent* analyzerPtr);


private:

    AnalyzerComponent* analyzer = nullptr;

    juce::AudioBuffer<float> analyserBuffer;
    std::mutex analyserMutex;

    juce::AudioProcessorValueTreeState parameters;
    std::vector<Biquad> biquads;

    float lastCutoff = -1.0f;
    float lastQ = -1.0f;
    float lastRipple = -1.0f;
    float lastGain = -1.0f;

    std::vector<Dsp::SimpleFilter<Dsp::ChebyshevI::LowPass<2>, 1>> chebyLowPassFilters;
    std::vector<Dsp::SimpleFilter<Dsp::ChebyshevI::HighPass<2>, 1>> chebyHighPassFilters;
    std::vector<Dsp::SimpleFilter<Dsp::ChebyshevI::BandPass<2>, 1>> chebyBandPassFilters;
    std::vector<Dsp::SimpleFilter<Dsp::ChebyshevI::BandStop<2>, 1>> chebyBandStopFilters;





    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AudioPluginAudioProcessor)
};

struct Coefficients {
    double a0,a1,a2,b1,b2;
};

inline Coefficients calculateButterworthLPF(float cutoff,  double sampleRate) {

    double theta_c = juce::MathConstants<double>::pi * cutoff / sampleRate;
    double C = 1.0 / tan(theta_c);

    Coefficients c{};
    c.a0 = 1.0 / (1.0 + juce::MathConstants<double>::sqrt2*C + C*C);
    c.a1 = 2.0 * c.a0;
    c.a2 = c.a0;
    c.b1 = 2.0 * c.a0 * (1.0 - C*C);
    c.b2 = c.a0 * (1.0 - juce::MathConstants<double>::sqrt2 * C + C*C);

    return c;
}

inline Coefficients calculateButterworthHPF(float cutoff,  double sampleRate) {

    double theta_c = juce::MathConstants<double>::pi * cutoff / sampleRate;
    double C = tan(theta_c);

    Coefficients c{};
    c.a0 = 1.0 / (1.0 + juce::MathConstants<double>::sqrt2*C + C*C);
    c.a1 = -2.0 * c.a0;
    c.a2 = c.a0;
    c.b1 = 2.0*c.a0 * (C*C - 1.0);
    c.b2 = c.a0 * (1.0 - juce::MathConstants<double>::sqrt2*C + C*C);

    return c;
}

inline Coefficients calculateButterworthBPF(float cutoff, float q, double sampleRate) {

    double theta_c = 2.0*juce::MathConstants<double>::pi * cutoff / sampleRate;
    double BW = cutoff / q;
    double delta_c = juce::MathConstants<double>::pi * BW / sampleRate;
    if (delta_c >= 0.95 * juce::MathConstants<double>::pi / 2.0)
        delta_c = 0.95 * juce::MathConstants<double>::pi / 2.0;

    double C = 1.0 / tan(delta_c);
    double D = 2.0*cos(theta_c);

    Coefficients c{};
    c.a0= 1.0 / (1.0 + C);
    c.a1 = 0.0;
    c.a2 = -c.a0;
    c.b1 = -c.a0 * (C*D);
    c.b2 = c.a0 * (C - 1.0);

    return c;
}

inline Coefficients calculateButterworthBSF(float cutoff, float q, double sampleRate) {

    double theta_c = 2.0*juce::MathConstants<double>::pi * cutoff / sampleRate;
    double BW = cutoff / q;
    double delta_c = juce::MathConstants<double>::pi * BW / sampleRate;
    if (delta_c >= 0.95*juce::MathConstants<double>::pi / 2.0) delta_c = 0.95*juce::MathConstants<double>::pi / 2.0;

    double C = tan(delta_c);
    double D = 2.0*cos(theta_c);

    Coefficients c{};
    c.a0 = 1.0 / (1.0 + C);
    c.a1 = -c.a0 * D;
    c.a2 = c.a0;
    c.b1 = -c.a0 * D;
    c.b2 = c.a0 * (1.0 - C);

    return c;
}

inline Coefficients calculateParametricEQ(float cutoff, float q, float gain, double sampleRate) {


    float A = std::pow(10.0f, gain / 40.0f);
    float omega = 2.0f * juce::MathConstants<double>::pi * cutoff / sampleRate;
    float alpha = std::sin(omega) / (2.0f * q);
    float cos_omega = std::cos(omega);

    float b0 = 1.0f + alpha * A;
    float b1 = -2.0f * cos_omega;
    float b2 = 1.0f - alpha * A;
    float a0 = 1.0f + alpha / A;
    float a1 = -2.0f * cos_omega;
    float a2 = 1.0f - alpha / A;

    Coefficients c;
    c.a0 = b0 / a0;
    c.a1 = b1 / a0;
    c.a2 = b2 / a0;
    c.b1 = a1 / a0;
    c.b2 = a2 / a0;
    return c;
}