/*
==============================================================================

Compressor.cpp
Created: 8 Mar 2019 8:51:40pm
Author:  Douraid

==============================================================================
*/

#include "Compressor.h"

Compressor::Compressor(std::string eqBand, AudioProcessorValueTreeState& state)
// Initializer List
	:
	inBuffer(1, 1),
	state(state)
{
	parameterID = eqBand;
}

Compressor::~Compressor() {
}

//=========================================

void Compressor::prepareToPlay(double sampleRateIn)
{
	sampleRATE = sampleRateIn;
	previousOutLevel = 0;
}

void Compressor::processBlock(AudioBuffer<float>& buffer)
{
	M = round(buffer.getNumChannels() / 2);
	bufferSize = buffer.getNumSamples();

	threshold = *state.getRawParameterValue("threshold" + parameterID);
	ratio = *state.getRawParameterValue("ratio" + parameterID);
	gain = *state.getRawParameterValue("gain" + parameterID);
	tauAttack = *state.getRawParameterValue("attack" + parameterID);
	tauRelease = *state.getRawParameterValue("threshold" + parameterID);

	inBuffer.setSize(M, bufferSize);
	inBuffer.clear();

	for (int m = 0; m < M; ++m)		//iterate through the frames of the block, m is the current frame
	{
		if (threshold < 0)
		{
			inBuffer.clear(m, 0, bufferSize);

			// Get input from left and right channel and mix into buffer at equal magnitude
			inBuffer.addFrom(m, 0, buffer, m * 2, bufferSize, 0.5);
			inBuffer.addFrom(m, 0, buffer, m * 2 + 1, bufferSize, 0.5);
			//Run Compressor
			//compression(inBuffer, m);
			
			//Time to reach 63% of final value
			alphaAttack = exp(-1 / (0.001 * sampleRATE * tauAttack));
			alphaRelease = exp(-1 / (0.001 * sampleRATE * tauRelease));

			for (int i = 0; i < bufferSize; ++i)
			{
				//==============Compression Algorithm================
				//Level detection- estimate level using peak detector
				if (fabs(buffer.getWritePointer(m)[i]) < 0.000001)
					inGain = -120;
				else
					inGain = 20 * log10(fabs(buffer.getWritePointer(m)[i]));

				//Check if incoming audio gain higher than threshold, compress according to threshold and ratio
				if (inGain >= threshold)
					outGain = threshold + (inGain - threshold) / ratio;
				else
					outGain = inGain;
				outLevel = inGain - outGain;

				//Set outtput level for transition periods based on attack and release time
				if (inLevel>previousOutLevel)
					outLevel = alphaAttack * previousOutLevel + (1 - alphaAttack) *inLevel;
				else
					previousOutLevel = alphaRelease * previousOutLevel + (1 - alphaRelease) * inLevel;

				//find control
				control = pow(10, (gain - outLevel) / 20);
				previousOutLevel = outLevel;

				// apply make up gain to the audio signal
				buffer.getWritePointer(2 * m + 0)[i] *= control;
				buffer.getWritePointer(2 * m + 1)[i] *= control;
			}
		}
		gain = outGain / (inGain + control);
	}


}

//Compression algorithm in function
void Compressor::compression(AudioBuffer<float> &buffer, int m)
{

	alphaAttack = exp(-1 / (0.001 * sampleRATE * tauAttack));
	alphaRelease = exp(-1 / (0.001 * sampleRATE * tauRelease));

	for (int i = 0; i < bufferSize; ++i)
	{
		//Level detection- estimate level using peak detector
		if (fabs(buffer.getWritePointer(m)[i]) < 0.000001)
			inGain = -120;
		else
			inGain = 20 * log10(fabs(buffer.getWritePointer(m)[i]));

		//Gain computer- static apply input/output curve
		if (inGain >= threshold)
			outGain = threshold + (inGain - threshold) / ratio;
		else
			outGain = inGain;
		outLevel = inGain - outGain;

		//Ballistics- smoothing of the gain 
		if (inLevel>previousOutLevel)
			outLevel = alphaAttack * previousOutLevel + (1 - alphaAttack) *inLevel;
		else
			previousOutLevel = alphaRelease * previousOutLevel + (1 - alphaRelease) * inLevel;

		//find control
		control = pow(10, (gain - outLevel) / 20);
		previousOutLevel = outLevel;

	}

}


