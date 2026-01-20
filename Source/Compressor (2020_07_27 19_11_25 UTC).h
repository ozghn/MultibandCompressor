#pragma once

#include "../JuceLibraryCode/JuceHeader.h"
#include <stdio.h>
#include <string>


class Compressor
{
public:
	Compressor(std::string, AudioProcessorValueTreeState&);	//Constructor
	~Compressor();											//Destructor

	int bufferSize;

	void prepareToPlay(double sampleRate);

	//=========================

	void processBlock(AudioBuffer<float>& buffer);

	//=========================

	void compression(AudioBuffer<float> &buffer, int m);// compressor function

	//=================
	int M;

private:

	//Parameter ID to concatenate as suffix
	std::string parameterID;

	// parameter variables
	float ratio, threshold, gain, tauAttack, tauRelease;
	float alphaAttack, alphaRelease;
	float inGain, inLevel, outGain, outLevel, control, previousOutLevel;

	int sampleRATE;
	
	AudioBuffer<float> inBuffer;		//Audio buffer for processBlock

	AudioProcessorValueTreeState& state;

};


