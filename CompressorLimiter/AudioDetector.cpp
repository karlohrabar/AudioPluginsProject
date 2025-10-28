//
// Created by hrabar on 6/17/25.
//

#include "AudioDetector.h"

#include <complex>

AudioDetectorParameters AudioDetector::getParameters() {
    return this->params;
}

void AudioDetector::setParameters(const AudioDetectorParameters &parameters) {
    this->params = parameters;
    // --- safety check
    if (sampleRate <= 0.0)
        sampleRate = 44100.0; // fallback to safe default

    setAttackTime(params.attackTime_mSec);
    setReleaseTime(params.releaseTime_mSec);

}

double AudioDetector::processAudioSample(double xn)
{
    double input = fabs(xn);


    if (params.detectMode == TLD_AUDIO_DETECT_MODE_MS ||
        params.detectMode == TLD_AUDIO_DETECT_MODE_RMS)
        input *= input;

    double currEnvelope = 0.0;


    if (input > lastEnvelope)
        currEnvelope = attackTime * (lastEnvelope - input) + input;
    else
        currEnvelope = releaseTime * (lastEnvelope - input) + input;


    if (params.clampToUnityMax)
        currEnvelope = fmin(currEnvelope, 1.0);

    currEnvelope = fmax(currEnvelope, 0.0);

    lastEnvelope = currEnvelope;

    if (params.detectMode == TLD_AUDIO_DETECT_MODE_RMS)
        currEnvelope = pow(currEnvelope, 0.5);

    if (!params.detect_dB)
        return currEnvelope;

    if (currEnvelope <= 0)
    {
        return std::max(-96.0, 20.0* std::log10(currEnvelope));
    }

    return 20.0*std::log10(currEnvelope);
}

void AudioDetector::setSampleRate(double sampleRate) {
    this->sampleRate = sampleRate;
}

void AudioDetector::setAttackTime(double attack_in_ms)
{
    if (params.attackTime_mSec == attack_in_ms)
        return;

    params.attackTime_mSec = attack_in_ms;
    attackTime = std::exp(-1.0 / (0.001 * attack_in_ms * sampleRate));
}


void AudioDetector::setReleaseTime(double release_in_ms)
{
    if (params.releaseTime_mSec == release_in_ms)
        return;

    params.releaseTime_mSec = release_in_ms;
    releaseTime = std::exp(-1.0 / (0.001 * release_in_ms * sampleRate));
}
