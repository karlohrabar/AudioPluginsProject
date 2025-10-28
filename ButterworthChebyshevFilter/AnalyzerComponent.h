//
// Created by hrabar on 6/26/25.
//

#ifndef ANALYZERCOMPONENT_H
#define ANALYZERCOMPONENT_H
#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_dsp/juce_dsp.h>
#include <juce_events/juce_events.h>




class AnalyzerComponent : public juce::Component,
                         private juce::Timer{

public:

    AnalyzerComponent();

    void pushSamplesFromBuffer (const juce::AudioBuffer<float>& buffer);

    void paint(juce::Graphics &g) override;
    void resized() override;

    enum {
        fftOrder = 11,
        fftSize = 1 << fftOrder,
        scopeSize = 512
    };



private:

    static constexpr float silenceThreshold = 0.0001f;

    juce::dsp::FFT forwardFFT;
    juce::dsp::WindowingFunction<float> window;

    float fifo[fftSize];
    float fftData[2 * fftSize];
    int fifoIndex = 0;
    bool nextFFTBlockReady = false;
    float scopeData[scopeSize];

    void pushNextSampleIntoFifo (float sample) noexcept;
    void timerCallback() override;
    void drawNextFrameOfSpectrum();
    void drawFrame(juce::Graphics& g);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AnalyzerComponent)

};





#endif //ANALYZERCOMPONENT_H
