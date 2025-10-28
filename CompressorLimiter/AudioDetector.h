//
// Created by hrabar on 6/17/25.
//

#ifndef AUDIODETECTOR_H
#define AUDIODETECTOR_H


const unsigned int TLD_AUDIO_DETECT_MODE_PEAK = 0;
const unsigned int TLD_AUDIO_DETECT_MODE_MS = 1;
const unsigned int TLD_AUDIO_DETECT_MODE_RMS = 2;
const double TLD_AUDIO_ENVELOPE_ANALOG_TC = -0.99967234081320612357829304641019;

struct AudioDetectorParameters {
  AudioDetectorParameters()
  : detect_dB(true), clampToUnityMax(false)
  {
  }
  AudioDetectorParameters& operator=(const AudioDetectorParameters& params)	// need this override for collections to work
  {
    if (this == &params)
      return *this;
    attackTime_mSec = params.attackTime_mSec;
    releaseTime_mSec = params.releaseTime_mSec;
    detectMode = params.detectMode;
    detect_dB = params.detect_dB;
    clampToUnityMax = params.clampToUnityMax;
    return *this;
  }

  double attackTime_mSec = 0.0;
  double releaseTime_mSec = 0.0;
  unsigned int  detectMode = 0;
  bool detect_dB = false;
  bool clampToUnityMax = true;
};



class AudioDetector {

public:
  virtual ~AudioDetector() = default;

  AudioDetectorParameters getParameters();
  void setParameters(const AudioDetectorParameters &parameters);

  void reset(double sampleRate) {
    this->sampleRate = sampleRate;
    lastEnvelope = 0.0;

  }

  double processAudioSample(double xn);
  void setSampleRate(double sampleRate);


  private:

  AudioDetectorParameters params;
  double attackTime = 0.0;
  double releaseTime = 0.0;
  double sampleRate = 44100;
  double lastEnvelope = 0.0;

  void setAttackTime(double attack_in_ms);
  void setReleaseTime(double release_in_ms);




};



#endif //AUDIODETECTOR_H
