//
// Created by hrabar on 6/17/25.
//

#include "DynamicsProcessor.h"

#include <complex>

#include <cmath>
#include <iostream>
#include <bits/stl_algo.h>

void DynamicsProcessor::setParameters(const DynamicsProcessorParameters &_parameters) {

    parameters = _parameters;

    AudioDetectorParameters detectorParams;
    detectorParams.attackTime_mSec = parameters.attackTime_mSec;
    detectorParams.releaseTime_mSec = parameters.releaseTime_mSec;
	detectorParams.detect_dB = true;
	detectorParams.clampToUnityMax = false;
    detector.setParameters(detectorParams);
}

double DynamicsProcessor::computeGain(double detect_dB) {

    double output_dB = 0.0;

	if (std::isnan(detect_dB) || std::isinf(detect_dB))
		detect_dB = -96.0;

	if (parameters.calculation == dynamicsProcessorType::kCompressor)
		{
			// --- hard knee
			if (!parameters.softKnee)
			{
				// --- below threshold, unity
				if (detect_dB <= parameters.threshold_dB)
					output_dB = detect_dB;
				else// --- above threshold, compress
				{
					if (parameters.hardLimitGate) // is limiter?
						output_dB = parameters.threshold_dB;
					else
						output_dB = parameters.threshold_dB + (detect_dB - parameters.threshold_dB) / parameters.ratio;
				}
			}
			else // --- calc gain with knee
			{
				// --- left side of knee, outside of width, unity gain zone
				if (2.0*(detect_dB - parameters.threshold_dB) < -parameters.kneeWidth_dB)
					output_dB = detect_dB;
				// --- else inside the knee,
				else if (2.0*(std::fabs(detect_dB - parameters.threshold_dB)) <= parameters.kneeWidth_dB)
				{
					if (parameters.hardLimitGate)	// --- is limiter?
						output_dB = detect_dB - pow((detect_dB - parameters.threshold_dB + (parameters.kneeWidth_dB / 2.0)), 2.0) / (2.0*parameters.kneeWidth_dB);
					else // --- 2nd order poly
						output_dB = detect_dB + (((1.0 / parameters.ratio) - 1.0) * pow((detect_dB - parameters.threshold_dB + (parameters.kneeWidth_dB / 2.0)), 2.0)) / (2.0*parameters.kneeWidth_dB);
				}
				// --- right of knee, compression zone
				else if (2.0*(detect_dB - parameters.threshold_dB) > parameters.kneeWidth_dB)
				{
					if (parameters.hardLimitGate) // --- is limiter?
						output_dB = parameters.threshold_dB;
					else
						output_dB = parameters.threshold_dB + (detect_dB - parameters.threshold_dB) / parameters.ratio;
				}
			}
		}
	else if (parameters.calculation == dynamicsProcessorType::kDownwardExpander)
		{
			// --- hard knee
			// --- NOTE: soft knee is not technically possible with a gate because there
			//           is no "left side" of the knee
			if (!parameters.softKnee || parameters.hardLimitGate)
			{
				// --- above threshold, unity gain
				if (detect_dB >= parameters.threshold_dB)
					output_dB = detect_dB;
				else
				{
					if (parameters.hardLimitGate) // --- gate: -inf(dB)
						output_dB = -96.0;
					else
						output_dB = parameters.threshold_dB + (detect_dB - parameters.threshold_dB) * parameters.ratio;
				}
			}
			else // --- calc gain with knee
			{
				// --- right side of knee, unity gain zone
				if (2.0*(detect_dB - parameters.threshold_dB) > parameters.kneeWidth_dB)
					output_dB = detect_dB;
				// --- in the knee
				else if (2.0*(fabs(detect_dB - parameters.threshold_dB)) > -parameters.kneeWidth_dB)
					output_dB = ((parameters.ratio - 1.0) * pow((detect_dB - parameters.threshold_dB - (parameters.kneeWidth_dB / 2.0)), 2.0)) / (2.0*parameters.kneeWidth_dB);
				// --- left side of knee, downward expander zone
				else if (2.0*(detect_dB - parameters.threshold_dB) <= -parameters.kneeWidth_dB)
					output_dB = parameters.threshold_dB + (detect_dB - parameters.threshold_dB) * parameters.ratio;
			}
		}

		// --- convert gain; store values for user meters
		parameters.gainReduction_dB = output_dB - detect_dB;
		parameters.gainReduction = pow(10.0, (parameters.gainReduction_dB) / 20.0);

		if (std::isnan(parameters.gainReduction) || std::isinf(parameters.gainReduction))
			parameters.gainReduction = 1.0;

		parameters.gainReduction = std::clamp(parameters.gainReduction, 0.0, 10.0);
		// --- the current gain coefficient value
		return parameters.gainReduction;
}

double DynamicsProcessor::processAudioSample(double xn) {

	double detect_dB = detector.processAudioSample(xn);

	double gr = computeGain(detect_dB);

	double makeupGain = pow(10.0, parameters.outputGain_dB / 20.0);


	return xn * gr * makeupGain;
}

AudioDetector& DynamicsProcessor::getAudioDetector(){
  return detector;
}
