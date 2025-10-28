//
// Created by hrabar on 6/17/25.
//

#ifndef DYNAMICSPROCESSOR_H
#define DYNAMICSPROCESSOR_H
#include "AudioDetector.h"


enum class dynamicsProcessorType{

  kCompressor,
  kDownwardExpander
  };


struct DynamicsProcessorParameters
{
  DynamicsProcessorParameters() {}
  /** all FXObjects parameter objects require overloaded= operator so remember to add new entries if you add new variables. */
  DynamicsProcessorParameters& operator=(const DynamicsProcessorParameters& params)	// need this override for collections to work
  {
    if (this == &params)
      return *this;

    ratio = params.ratio;
    threshold_dB = params.threshold_dB;
    kneeWidth_dB = params.kneeWidth_dB;
    hardLimitGate = params.hardLimitGate;
    softKnee = params.softKnee;
    calculation = params.calculation;
    attackTime_mSec = params.attackTime_mSec;
    releaseTime_mSec = params.releaseTime_mSec;
    outputGain_dB = params.outputGain_dB;
    gainReduction = params.gainReduction;
    gainReduction_dB = params.gainReduction_dB;
    return *this;
  }

  // --- individual parameters
  double ratio = 50.0;				///< processor I/O gain ratio
  double threshold_dB = -10.0;		///< threshold in dB
  double kneeWidth_dB = 10.0;			///< knee width in dB for soft-knee operation
  bool hardLimitGate = false;			///< threshold in dB
  bool softKnee = true;				///< soft knee flag
  dynamicsProcessorType calculation = dynamicsProcessorType::kCompressor; ///< processor calculation type
  double attackTime_mSec = 0.0;		///< attack mSec
  double releaseTime_mSec = 0.0;		///< release mSec
  double outputGain_dB = 0.0;			///< make up gain

  // --- outbound values, for owner to use gain-reduction metering
  double gainReduction = 1.0;			///< output value for gain reduction that occurred
  double gainReduction_dB = 0.0;		///< output value for gain reduction that occurred in dB
};


class DynamicsProcessor {

public:

  virtual bool reset(double sampleRate) {
    sidechainInputSample = 0.0;
    detector.reset(sampleRate);

    AudioDetectorParameters detectorParams = detector.getParameters();
    detectorParams.clampToUnityMax = false;
    detectorParams.detect_dB  = true;
    detector.setParameters(detectorParams);
    return true;
  }

  DynamicsProcessorParameters getParameters() const {
    return parameters;
  }
  void setParameters(const DynamicsProcessorParameters& _parameters);

  AudioDetector& getAudioDetector();

  double computeGain (double detect_dB);
  double processAudioSample (double xn);

private:
    DynamicsProcessorParameters parameters;
    AudioDetector detector;
    double sidechainInputSample = 0.0;



};


#endif //DYNAMICSPROCESSOR_H
