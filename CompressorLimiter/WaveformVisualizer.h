//
// Created by hrabar on 6/28/25.
//

#ifndef WAVEFORMVISUALIZER_H
#define WAVEFORMVISUALIZER_H
//#include <juce_core/threads/juce_CriticalSection.h>
#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_dsp/juce_dsp.h>
#include <juce_events/juce_events.h>


class WaveformVisualizer : public juce::Component,
private juce::Timer{

public:
    WaveformVisualizer();

    void pushSample(float sample);
    void paint(juce::Graphics& g) override;
private:

    void drawGrid(juce::Graphics& g);

    void timerCallback() override;


    static constexpr int bufferSize = 2048;
    float circularBuffer[bufferSize] = {};
    int circularIndex = 0;
    juce::CriticalSection bufferLock;


};


#endif //WAVEFORMVISUALIZER_H
