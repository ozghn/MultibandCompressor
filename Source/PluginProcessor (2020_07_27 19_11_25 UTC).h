/*
  ==============================================================================

    This file was auto-generated!

    It contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#pragma once

#include "../JuceLibraryCode/JuceHeader.h"
#include "Compressor.h"

//==============================================================================
/**
*/
class MultibandCompressorAudioProcessor : public AudioProcessor
{
public:
	//==============================================================================
	MultibandCompressorAudioProcessor();
	~MultibandCompressorAudioProcessor();

	//==============================================================================
	void prepareToPlay(double sampleRate, int samplesPerBlock) override;
	void releaseResources() override;

#ifndef JucePlugin_PreferredChannelConfigurations
	bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
#endif

	void processBlock(AudioBuffer<float>&, MidiBuffer&) override;

	//==============================================================================
	AudioProcessorEditor* createEditor() override;
	bool hasEditor() const override;

	//==============================================================================
	const String getName() const override;

	bool acceptsMidi() const override;
	bool producesMidi() const override;
	bool isMidiEffect() const override;
	double getTailLengthSeconds() const override;

	//==============================================================================
	int getNumPrograms() override;
	int getCurrentProgram() override;
	void setCurrentProgram(int index) override;
	const String getProgramName(int index) override;
	void changeProgramName(int index, const String& newName) override;

	//==============================================================================
	void getStateInformation(MemoryBlock& destData) override;
	void setStateInformation(const void* data, int sizeInBytes) override;

	AudioProcessorValueTreeState& getState();
	float rawValueLo, rawValueHi;

	AudioProcessorValueTreeState state;

	void setLowEQCoefficients(float);
	void setHighEQCoefficients(float);



private:

	//4 filters per band, 1 per channel, 2 cascaded to get 4th order Butterworth
	std::vector<IIRFilter> lowBandFilters{ 4 };
	std::vector<IIRFilter> highBandFilters{ 4 };
	std::vector<IIRFilter> lowMidBandFilters{ 4 };
	std::vector<IIRFilter> highMidBandFilters{ 4 };

	float lastEQLow;
	float lastEQHigh;

	std::unique_ptr<Compressor> loBandCompressor;
	std::unique_ptr<Compressor> midBandCompressor;
	std::unique_ptr<Compressor> hiBandCompressor;

	//==============================================================================
	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MultibandCompressorAudioProcessor)
};
