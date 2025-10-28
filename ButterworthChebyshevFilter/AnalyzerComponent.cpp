//
// Created by hrabar on 6/26/25.
//

#include "AnalyzerComponent.h"

#include <complex>
#include <cstring>
#include <juce_gui_basics/juce_gui_basics.h>

AnalyzerComponent::AnalyzerComponent()
    :forwardFFT(fftOrder),
    window(fftSize, juce::dsp::WindowingFunction<float>::hann)

{
    setOpaque(true);
    startTimerHz(60);
}

void AnalyzerComponent::pushSamplesFromBuffer(const juce::AudioBuffer<float> &buffer) {
    // Calculate RMS over all channels and samples
    float rms = 0.0f;
    int numSamples = buffer.getNumSamples();
    int numChannels = buffer.getNumChannels();

    for (int ch = 0; ch < numChannels; ++ch)
    {
        const float* channelData = buffer.getReadPointer(ch);
        for (int i = 0; i < numSamples; ++i)
        {
            rms += channelData[i] * channelData[i];
        }
    }

    rms = std::sqrt(rms / (numSamples * numChannels));

    if (rms < silenceThreshold)
    {
        for (int i = 0; i < scopeSize; ++i)
            scopeData[i] = 0.0f;

        nextFFTBlockReady = false;
        return;
    }

    for (int ch = 0; ch < numChannels; ++ch)
    {
        const float* channelData = buffer.getReadPointer(ch);
        for (int i = 0; i < numSamples; ++i)
            pushNextSampleIntoFifo(channelData[i]);
    }
}


void AnalyzerComponent::paint(juce::Graphics &g) {
    g.fillAll(juce::Colours::black);

    g.setColour(juce::Colours::lime);

    drawFrame(g);
}

void AnalyzerComponent::resized() {

}

void AnalyzerComponent::pushNextSampleIntoFifo(float sample) noexcept {
    if (fifoIndex == fftSize) {
        if (! nextFFTBlockReady) {
            juce::zeromem(fftData, sizeof(fftData));
            memcpy(fftData, fifo, sizeof(fifo));
            nextFFTBlockReady = true;
        }

        fifoIndex = 0;
    }

    fifo[fifoIndex++] = sample;

}

void AnalyzerComponent::timerCallback()
{
    if (nextFFTBlockReady)
    {
        drawNextFrameOfSpectrum();
        nextFFTBlockReady = false;
        repaint();
    }

}

void AnalyzerComponent::drawNextFrameOfSpectrum()
{
    window.multiplyWithWindowingTable(fftData, fftSize); // Apply window
    forwardFFT.performFrequencyOnlyForwardTransform(fftData); // FFT

    auto maxLevel = juce::FloatVectorOperations::findMaximum(fftData, fftSize);

    constexpr float silenceThreshold = -80.0f; // in dB
    auto maxLevelDB = juce::Decibels::gainToDecibels(maxLevel, -100.0f);

    if (maxLevelDB < silenceThreshold)
    {
        // Too quiet – fill scopeData with zero
        juce::FloatVectorOperations::clear(scopeData, scopeSize);
        return;
    }

    // Proceed to fill scopeData normally
    auto mindB = -60.0f;
    auto maxdB = 0.0f;

    for (int i = 0; i < scopeSize; ++i)
    {
        auto fftIndex = juce::jlimit(0, fftSize/2 - 1, i * fftSize / scopeSize);
        auto level = juce::Decibels::gainToDecibels(fftData[fftIndex], mindB);
        auto normLevel = juce::jmap(level, mindB, maxdB, 0.0f, 1.0f);
        scopeData[i] = normLevel;
    }

}

void AnalyzerComponent::drawFrame(juce::Graphics& g)
{
    juce::Path path;
    auto bounds = getLocalBounds();
    auto width = bounds.getWidth();
    auto height = bounds.getHeight();

    // Only draw up to Nyquist
    const int usefulScopeSize = scopeSize / 2;
    const float binWidth = static_cast<float>(width) / static_cast<float>(usefulScopeSize);

    // Start path
    path.startNewSubPath(0.0f, height - scopeData[0] * height);

    for (int i = 1; i < usefulScopeSize; ++i)
    {
        float x = i * binWidth;
        //float y = height - juce::jlimit(0.0f, 1.0f, scopeData[i]) * height;
        const float topMargin = 10.0f;
        const float bottomMargin = 10.0f;
        const float availableHeight = height - topMargin - bottomMargin;

        float y = topMargin + (1.0f - juce::jlimit(0.0f, 1.0f, scopeData[i])) * availableHeight;

        path.lineTo(x, y);
    }

    g.setColour(juce::Colours::cyan);
    g.strokePath(path, juce::PathStrokeType(2.0f));
}
