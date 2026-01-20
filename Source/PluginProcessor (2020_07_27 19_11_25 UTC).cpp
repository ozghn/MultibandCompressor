/*
==============================================================================

This file was auto-generated!

It contains the basic framework code for a JUCE plugin processor.

==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
MultibandCompressorAudioProcessor::MultibandCompressorAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
	: AudioProcessor(BusesProperties()
#if ! JucePlugin_IsMidiEffect
#if ! JucePlugin_IsSynth
		.withInput("Input", AudioChannelSet::stereo(), true)
#endif
		.withOutput("Output", AudioChannelSet::stereo(), true)
#endif
	),
	state(*this, nullptr, "PARAMETERS",		//Use to setup parameter sliders takes (parameterID, parameter name, range of values, default value)
		{
			std::make_unique<AudioParameterFloat>("eqLo", "Low Band", NormalisableRange<float>(150, 600, 1), 500.0f),
			std::make_unique<AudioParameterFloat>("eqHi", "High Band", NormalisableRange<float>(1000, 5000, 1), 3000.0f),

			std::make_unique<AudioParameterFloat>("thresholdLow", "Threshold Low", NormalisableRange<float>(-80.f, 0.f, 0.01f), 0.0f),
			std::make_unique<AudioParameterFloat>("thresholdMid", "Threshold Mid",NormalisableRange<float>(-80.f, 0.f, 0.01f), 0.0f),
			std::make_unique<AudioParameterFloat>("thresholdHigh", "Threshold High", NormalisableRange<float>(-80.f, 0.f, 0.01f), 0.0f),

			std::make_unique<AudioParameterFloat>("ratioLow", "Ratio Low", NormalisableRange<float>(1, 50, 0.01f), 1.0f),
			std::make_unique<AudioParameterFloat>("ratioMid", "Ratio Mid", NormalisableRange<float>(1, 50, 0.01f), 1.0f),
			std::make_unique<AudioParameterFloat>("ratioHigh", "Ratio High", NormalisableRange<float>(1, 50, 0.01f), 1.0f),

			std::make_unique<AudioParameterFloat>("gainLow", "Gain Low", NormalisableRange<float>(-20, 20, 0.1f), 1.0f),
			std::make_unique<AudioParameterFloat>("gainMid", "Gain Mid", NormalisableRange<float>(-20, 20, 0.1f), 1.0f),
			std::make_unique<AudioParameterFloat>("gainHigh", "Gain High", NormalisableRange<float>(-20, 20, 0.1f), 1.0f),

			std::make_unique<AudioParameterFloat>("attackLow", "Attack Low", NormalisableRange<float>(5, 100, 0.01f), 5.0f),
			std::make_unique<AudioParameterFloat>("attackMid", "Attack Mid", NormalisableRange<float>(5, 100, 0.01f), 5.0f),
			std::make_unique<AudioParameterFloat>("attackHigh", "Attack High", NormalisableRange<float>(5, 100, 0.01f), 5.0f),

			std::make_unique<AudioParameterFloat>("releaseLow", "Release Low", NormalisableRange<float>(5, 100, 0.01f), 5.0f),
			std::make_unique<AudioParameterFloat>("releaseMid", "Release Mid", NormalisableRange<float>(5, 100, 0.01f), 5.0f),
			std::make_unique<AudioParameterFloat>("releaseHigh", "Release High", NormalisableRange<float>(5, 100, 0.01f), 5.0f)


		})
#endif
{
}

MultibandCompressorAudioProcessor::~MultibandCompressorAudioProcessor()
{
}

//==============================================================================
const String MultibandCompressorAudioProcessor::getName() const
{
	return JucePlugin_Name;
}

bool MultibandCompressorAudioProcessor::acceptsMidi() const
{
#if JucePlugin_WantsMidiInput
	return true;
#else
	return false;
#endif
}

bool MultibandCompressorAudioProcessor::producesMidi() const
{
#if JucePlugin_ProducesMidiOutput
	return true;
#else
	return false;
#endif
}

bool MultibandCompressorAudioProcessor::isMidiEffect() const
{
#if JucePlugin_IsMidiEffect
	return true;
#else
	return false;
#endif
}

double MultibandCompressorAudioProcessor::getTailLengthSeconds() const
{
	return 0.0;
}

int MultibandCompressorAudioProcessor::getNumPrograms()
{
	return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
				// so this should be at least 1, even if you're not really implementing programs.
}

int MultibandCompressorAudioProcessor::getCurrentProgram()
{
	return 0;
}

void MultibandCompressorAudioProcessor::setCurrentProgram(int index)
{
}

const String MultibandCompressorAudioProcessor::getProgramName(int index)
{
	return {};
}

void MultibandCompressorAudioProcessor::changeProgramName(int index, const String& newName)
{
}

//==============================================================================
void MultibandCompressorAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
	// Use this method as the place to do any pre-playback
	// initialisation that you need..
	
	//set Coefficients based on current parameters
	this->setHighEQCoefficients(sampleRate);
	this->setLowEQCoefficients(sampleRate);

	//Create instances of the compressor class for each band
	loBandCompressor = std::make_unique<Compressor>("Low", this->getState());
	midBandCompressor = std::make_unique<Compressor>("Mid", this->getState());
	hiBandCompressor = std::make_unique<Compressor>("High", this->getState());

	//Prepare compressor class for processBlock()
	loBandCompressor->prepareToPlay(sampleRate);
	midBandCompressor->prepareToPlay(sampleRate);
	hiBandCompressor->prepareToPlay(sampleRate);
}

void MultibandCompressorAudioProcessor::releaseResources()
{
	// When playback stops, you can use this as an opportunity to free up any
	// spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool MultibandCompressorAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
#if JucePlugin_IsMidiEffect
	ignoreUnused(layouts);
	return true;
#else
	// This is the place where you check if the layout is supported.
	// In this template code we only support mono or stereo.
	if (layouts.getMainOutputChannelSet() != AudioChannelSet::mono()
		&& layouts.getMainOutputChannelSet() != AudioChannelSet::stereo())
		return false;

	// This checks if the input layout matches the output layout
#if ! JucePlugin_IsSynth
	if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
		return false;
#endif

	return true;
#endif
}
#endif

void MultibandCompressorAudioProcessor::processBlock(AudioBuffer<float>& buffer, MidiBuffer& midiMessages)
{
	ScopedNoDenormals noDenormals;
	auto totalNumInputChannels = getTotalNumInputChannels();
	auto totalNumOutputChannels = getTotalNumOutputChannels();
	auto numSamples = buffer.getNumSamples();	//Get number of samples for filters

	//Copy the buffer into three buffers, one for each band
	AudioBuffer<float> loOutBuffer;
	AudioBuffer<float> midOutBuffer;
	AudioBuffer<float> hiOutBuffer;
	loOutBuffer.makeCopyOf(buffer);
	midOutBuffer.makeCopyOf(buffer);
	hiOutBuffer.makeCopyOf(buffer);

	auto sampleR = getSampleRate();

	//Get crossover cutoff frequency parameter values if parameter values have changed (so as to not compute the coefficients every block)
	if (*state.getRawParameterValue("eqLo") != lastEQLow)
		this->setLowEQCoefficients(sampleR);
	if (*state.getRawParameterValue("eqHi") != lastEQLow)
		this->setHighEQCoefficients(sampleR);

	//4th order low-pass
	for (int i = 0; i < 4; i++)
		lowBandFilters[i].processSamples(loOutBuffer.getWritePointer(i % 2), numSamples);

	//4th order band pass
	for (int i = 0; i < 4; i++)
		lowMidBandFilters[i].processSamples(midOutBuffer.getWritePointer(i % 2), numSamples);

	for (int i = 0; i < 4; i++)
		highMidBandFilters[i].processSamples(midOutBuffer.getWritePointer(i % 2), numSamples);
	//4th order high pass
	for (int i = 0; i < 4; i++)
		highBandFilters[i].processSamples(hiOutBuffer.getWritePointer(i % 2), numSamples);

	loBandCompressor->processBlock(loOutBuffer);			//pass EQed buffers to respective compressors
	midBandCompressor->processBlock(midOutBuffer);
	hiBandCompressor->processBlock(hiOutBuffer);

	for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
		buffer.clear(i, 0, buffer.getNumSamples());

	// This is the place where you'd normally do the guts of your plugin's
	// audio processing...
	// Make sure to reset the state if your inner loop is processing
	// the samples and the outer loop is handling the channels.
	// Alternatively, you can process the samples with the channels
	// interleaved by keeping the same state.
	buffer.clear();
	for (int channel = 0; channel < totalNumInputChannels; ++channel)
	{
		//Add compressed bands to buffer
		buffer.addFrom(channel, 0, loOutBuffer, channel, 0, numSamples);
		buffer.addFrom(channel, 0, midOutBuffer, channel, 0, numSamples);
		buffer.addFrom(channel, 0, hiOutBuffer, channel, 0, numSamples);

		//auto* channelData = buffer.getWritePointer(channel);
		// ..do something to the data...
	}
}

AudioProcessorValueTreeState& MultibandCompressorAudioProcessor::getState() {

	return state;
}

//==============================================================================
bool MultibandCompressorAudioProcessor::hasEditor() const
{
	return true; // (change this to false if you choose to not supply an editor)
}

//========USER METHODS================

AudioProcessorEditor* MultibandCompressorAudioProcessor::createEditor()
{
	return new MultibandCompressorAudioProcessorEditor(*this);
}

void MultibandCompressorAudioProcessor::setLowEQCoefficients(float sampleR) {
	//Set coefficients for low cutoff frequency
	for (int i = 0; i < 4; i++) {
		lowBandFilters[i].setCoefficients(IIRCoefficients::makeLowPass(sampleR, *state.getRawParameterValue("eqLo")));
		lowMidBandFilters[i].setCoefficients(IIRCoefficients::makeHighPass(sampleR, *state.getRawParameterValue("eqLo")));
	}
	lastEQLow = *state.getRawParameterValue("eqLo");	//remember parameter value at last state, update only when there is a change
}

void MultibandCompressorAudioProcessor::setHighEQCoefficients(float sampleR) {
	//Set coefficients for high cutoff frequency
	for (int i = 0; i < 4; i++) {
		highBandFilters[i].setCoefficients(IIRCoefficients::makeHighPass(sampleR, *state.getRawParameterValue("eqHi")));
		highMidBandFilters[i].setCoefficients(IIRCoefficients::makeLowPass(sampleR, *state.getRawParameterValue("eqHi")));
	}
	lastEQHigh = *state.getRawParameterValue("eqHi");
}

//==============================================================================
void MultibandCompressorAudioProcessor::getStateInformation(MemoryBlock& destData)
{
	// You should use this method to store your parameters in the memory block.
	// You could do that either as raw data, or use the XML or ValueTree classes
	// as intermediaries to make it easy to save and load complex data.
	MemoryOutputStream stream(destData, false);
	state.state.writeToStream(stream);
}

void MultibandCompressorAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
	// You should use this method to restore your parameters from this memory block,
	// whose contents will have been created by the getStateInformation() call.
	ValueTree tree = ValueTree::readFromData(data, sizeInBytes);

	if (tree.isValid())
		state.state = tree;

}

//==============================================================================
// This creates new instances of the plugin..
AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
	return new MultibandCompressorAudioProcessor();
}
