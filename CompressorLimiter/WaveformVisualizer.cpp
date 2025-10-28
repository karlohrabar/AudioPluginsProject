//
// Created by hrabar on 6/28/25.
//

#include "WaveformVisualizer.h"


WaveformVisualizer::WaveformVisualizer() {
    startTimerHz(60);
}

void WaveformVisualizer::pushSample(float sample) {
    const juce::ScopedLock lock(bufferLock);
    circularBuffer[circularIndex] = sample;
    circularIndex = (circularIndex + 1) % bufferSize;
}

void WaveformVisualizer::paint(juce::Graphics &g) {
    g.fillAll(juce::Colours::black);
    drawGrid(g);

    g.setColour(juce::Colours::lime);
    juce::Path path;

    auto bounds = getLocalBounds();
    int w = bounds.getWidth();
    int h = bounds.getHeight();

    const juce::ScopedLock lock(bufferLock);
    int startIdx = (circularIndex + 1) % bufferSize;

    for (int i = 0; i < w; ++i)
    {
        int bufferIdx = (startIdx + i * bufferSize / w) % bufferSize;
        float sample = circularBuffer[bufferIdx];
        float y = juce::jmap(sample, -1.0f,
            1.0f,
            (float)h,
            0.0f);

        if (i == 0)
            path.startNewSubPath((float)i, y);
        else
            path.lineTo((float)i, y);
    }

    g.strokePath(path, juce::PathStrokeType(2.0f));
}

void WaveformVisualizer::drawGrid(juce::Graphics &g) {
    g.setColour(juce::Colours::darkgrey);
    g.setFont(10.0f);

    auto h = getHeight();
    for (float db = -1.0f; db <= 1.0f; db += 0.5f)
    {
        float y = juce::jmap(db, 1.0f, -1.0f, 0.0f, (float)h);
        g.drawHorizontalLine((int)y, 0.0f, (float)getWidth());

        juce::String label = juce::String(db, 1);
        g.setColour(juce::Colours::white);
        g.drawText(label, 2, (int)y - 6, 40, 12, juce::Justification::left);
        g.setColour(juce::Colours::darkgrey);
    }
}

void WaveformVisualizer::timerCallback() {
    repaint();
}


