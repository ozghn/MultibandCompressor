/*
==============================================================================

This file was auto-generated!

It contains the basic framework code for a JUCE plugin editor.

==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
MultibandCompressorAudioProcessorEditor::MultibandCompressorAudioProcessorEditor(MultibandCompressorAudioProcessor& p)
	: AudioProcessorEditor(&p), processor(p)
{
	// Make sure that before the constructor has finished, you've set the
	// editor's size to whatever you need it to be.
	setSize(800, 400);

	//===========================Slider UI==============================
	//EQ
	eqLoKnob.setSliderStyle(Slider::Rotary);                        //Slider Style
	eqLoKnob.setTextBoxStyle(Slider::NoTextBox, false, 100, 100);   //TextBox
	eqLoKnob.setPopupDisplayEnabled(true, true, this);              //Show value when parameter changed

	eqHiKnob.setSliderStyle(Slider::Rotary);
	eqHiKnob.setTextBoxStyle(Slider::NoTextBox, false, 100, 100);
	eqHiKnob.setPopupDisplayEnabled(true, true, this);

	//Threshold
	thresholdLowKnob.setSliderStyle(Slider::Rotary);
	thresholdMidKnob.setSliderStyle(Slider::Rotary);
	thresholdHighKnob.setSliderStyle(Slider::Rotary);
	thresholdLowKnob.setTextBoxStyle(Slider::NoTextBox, false, 100, 100);
	thresholdMidKnob.setTextBoxStyle(Slider::NoTextBox, false, 100, 100);
	thresholdHighKnob.setTextBoxStyle(Slider::NoTextBox, false, 100, 100);
	thresholdLowKnob.setPopupDisplayEnabled(true, true, this);
	thresholdMidKnob.setPopupDisplayEnabled(true, true, this);
	thresholdHighKnob.setPopupDisplayEnabled(true, true, this);

	//Ratio
	ratioLowKnob.setSliderStyle(Slider::Rotary);
	ratioMidKnob.setSliderStyle(Slider::Rotary);
	ratioHighKnob.setSliderStyle(Slider::Rotary);
	ratioLowKnob.setTextBoxStyle(Slider::NoTextBox, false, 100, 100);
	ratioMidKnob.setTextBoxStyle(Slider::NoTextBox, false, 100, 100);
	ratioHighKnob.setTextBoxStyle(Slider::NoTextBox, false, 100, 100);
	ratioLowKnob.setPopupDisplayEnabled(true, true, this);
	ratioMidKnob.setPopupDisplayEnabled(true, true, this);
	ratioHighKnob.setPopupDisplayEnabled(true, true, this);

	//Make up gain
	gainLowKnob.setSliderStyle(Slider::Rotary);
	gainMidKnob.setSliderStyle(Slider::Rotary);
	gainHighKnob.setSliderStyle(Slider::Rotary);
	gainLowKnob.setTextBoxStyle(Slider::NoTextBox, false, 100, 100);
	gainMidKnob.setTextBoxStyle(Slider::NoTextBox, false, 100, 100);
	gainHighKnob.setTextBoxStyle(Slider::NoTextBox, false, 100, 100);
	gainLowKnob.setPopupDisplayEnabled(true, true, this);
	gainMidKnob.setPopupDisplayEnabled(true, true, this);
	gainHighKnob.setPopupDisplayEnabled(true, true, this);

	//Attack Time
	attackLowKnob.setSliderStyle(Slider::Rotary);
	attackMidKnob.setSliderStyle(Slider::Rotary);
	attackHighKnob.setSliderStyle(Slider::Rotary);
	attackLowKnob.setTextBoxStyle(Slider::NoTextBox, false, 100, 100);
	attackMidKnob.setTextBoxStyle(Slider::NoTextBox, false, 100, 100);
	attackHighKnob.setTextBoxStyle(Slider::NoTextBox, false, 100, 100);
	attackLowKnob.setPopupDisplayEnabled(true, true, this);
	attackMidKnob.setPopupDisplayEnabled(true, true, this);
	attackHighKnob.setPopupDisplayEnabled(true, true, this);

	//Release Time
	releaseLowKnob.setSliderStyle(Slider::Rotary);
	releaseMidKnob.setSliderStyle(Slider::Rotary);
	releaseHighKnob.setSliderStyle(Slider::Rotary);
	releaseLowKnob.setTextBoxStyle(Slider::NoTextBox, false, 100, 100);
	releaseMidKnob.setTextBoxStyle(Slider::NoTextBox, false, 100, 100);
	releaseHighKnob.setTextBoxStyle(Slider::NoTextBox, false, 100, 100);
	releaseLowKnob.setPopupDisplayEnabled(true, true, this);
	releaseMidKnob.setPopupDisplayEnabled(true, true, this);
	releaseHighKnob.setPopupDisplayEnabled(true, true, this);



	//ADD&VISIBLE
	addAndMakeVisible(&eqLoKnob);
	addAndMakeVisible(&eqHiKnob);

	addAndMakeVisible(&thresholdLowKnob);
	addAndMakeVisible(&thresholdMidKnob);
	addAndMakeVisible(&thresholdHighKnob);

	addAndMakeVisible(&ratioLowKnob);
	addAndMakeVisible(&ratioMidKnob);
	addAndMakeVisible(&ratioHighKnob);

	addAndMakeVisible(&gainLowKnob);
	addAndMakeVisible(&gainMidKnob);
	addAndMakeVisible(&gainHighKnob);

	addAndMakeVisible(&attackLowKnob);
	addAndMakeVisible(&attackMidKnob);
	addAndMakeVisible(&attackHighKnob);

	addAndMakeVisible(&releaseLowKnob);
	addAndMakeVisible(&releaseMidKnob);
	addAndMakeVisible(&releaseHighKnob);


	//Set up Attachments with appropriate parameter IDs
	//takes a state, a string representing the parameterID and the slider to attach to
	eqLoValue = std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(processor.getState(), "eqLo", eqLoKnob);
	eqHiValue = std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(processor.getState(), "eqHi", eqHiKnob);

	thresholdLowValue = std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(processor.getState(), "thresholdLow", thresholdLowKnob);
	thresholdMidValue = std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(processor.getState(), "thresholdMid", thresholdMidKnob);
	thresholdHighValue = std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(processor.getState(), "thresholdHigh", thresholdHighKnob);

	ratioLowValue = std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(processor.getState(), "ratioLow", ratioLowKnob);
	ratioMidValue = std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(processor.getState(), "ratioMid", ratioMidKnob);
	ratioHighValue = std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(processor.getState(), "ratioHigh", ratioHighKnob);

	gainLowValue = std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(processor.getState(), "gainLow", gainLowKnob);
	gainMidValue = std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(processor.getState(), "gainMid", gainMidKnob);
	gainHighValue = std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(processor.getState(), "gainHigh", gainHighKnob);

	attackLowValue = std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(processor.getState(), "attackLow", attackLowKnob);
	attackMidValue = std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(processor.getState(), "attackMid", attackMidKnob);
	attackHighValue = std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(processor.getState(), "attackHigh", attackHighKnob);

	releaseLowValue = std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(processor.getState(), "releaseLow", releaseLowKnob);
	releaseMidValue = std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(processor.getState(), "releaseMid", releaseMidKnob);
	releaseHighValue = std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(processor.getState(), "releaseHigh", releaseHighKnob);

}

MultibandCompressorAudioProcessorEditor::~MultibandCompressorAudioProcessorEditor()
{
}

//==============================================================================
void MultibandCompressorAudioProcessorEditor::paint(Graphics& g)
{
	// (Our component is opaque, so we must completely fill the background with a solid colour)
	g.fillAll(getLookAndFeel().findColour(ResizableWindow::backgroundColourId));

	g.setColour(Colours::white);
	g.setFont(15.0f);

	//Filter cutoff control
	g.drawText("Low Filter", (getWidth() / 8) - 3 * 100 / 4, ((getHeight() / 4) * 1) - 100 / 2 - 60, 100, 100, Justification::centred, false);
	g.drawText("High Filter", (getWidth() / 8) - 3 * 100 / 4, ((getHeight() / 4) * 3) - 100 / 2 - 65, 100, 100, Justification::centred, false);

	//Low Band
	g.drawText("Low Band", ((getWidth() / 8) * 2), getHeight() - 70, 100, 100, Justification::centred, false);
	g.drawText("Threshold", ((getWidth() / 8) * 2), ((getHeight() / 4) * 1) - 100 / 2 - 55, 100, 100, Justification::centred, false);
	g.drawText("Attack", ((getWidth() / 8) * 2) - (100 / 2), ((getHeight() / 4) * 2) - 100 / 2 - 52, 100, 100, Justification::centred, false);
	g.drawText("Release", ((getWidth() / 8) * 3) - (100 / 2), ((getHeight() / 4) * 2) - 100 / 2 - 52, 100, 100, Justification::centred, false);
	g.drawText("Ratio", ((getWidth() / 8) * 2) - (100 / 2), ((getHeight() / 4) * 3) - 100 / 2 + 55, 100, 100, Justification::centred, false);
	g.drawText("Gain", ((getWidth() / 8) * 3) - (100 / 2), ((getHeight() / 4) * 3) - 100 / 2 + 55, 100, 100, Justification::centred, false);

	//Mid Band
	g.drawText("Mid Band", ((getWidth() / 8) * 4), getHeight() - 70, 100, 100, Justification::centred, false);
	g.drawText("Threshold", ((getWidth() / 8) * 4), ((getHeight() / 4) * 1) - 100 / 2 - 55, 100, 100, Justification::centred, false);
	g.drawText("Attack", ((getWidth() / 8) * 4) - (100 / 2), ((getHeight() / 4) * 2) - 100 / 2 - 52, 100, 100, Justification::centred, false);
	g.drawText("Release", ((getWidth() / 8) * 5) - (100 / 2), ((getHeight() / 4) * 2) - 100 / 2 - 52, 100, 100, Justification::centred, false);
	g.drawText("Ratio", ((getWidth() / 8) * 4) - (100 / 2), ((getHeight() / 4) * 3) - 100 / 2 + 55, 100, 100, Justification::centred, false);
	g.drawText("Gain", ((getWidth() / 8) * 5) - (100 / 2), ((getHeight() / 4) * 3) - 100 / 2 + 55, 100, 100, Justification::centred, false);

	//High Band
	g.drawText("High Band", ((getWidth() / 8) * 6), getHeight() - 70, 100, 100, Justification::centred, false);
	g.drawText("Threshold", ((getWidth() / 8) * 6), ((getHeight() / 4) * 1) - 100 / 2 - 55, 100, 100, Justification::centred, false);
	g.drawText("Attack", ((getWidth() / 8) * 6) - (100 / 2), ((getHeight() / 4) * 2) - 100 / 2 - 52, 100, 100, Justification::centred, false);
	g.drawText("Release", ((getWidth() / 8) * 7) - (100 / 2), ((getHeight() / 4) * 2) - 100 / 2 - 52, 100, 100, Justification::centred, false);
	g.drawText("Ratio", ((getWidth() / 8) * 6) - (100 / 2), ((getHeight() / 4) * 3) - 100 / 2 + 55, 100, 100, Justification::centred, false);
	g.drawText("Gain", ((getWidth() / 8) * 7) - (100 / 2), ((getHeight() / 4) * 3) - 100 / 2 + 55, 100, 100, Justification::centred, false);

}

void MultibandCompressorAudioProcessorEditor::resized()
{
	// This is generally where you'll want to lay out the positions of any
	// subcomponents in your editor..

	//Place Knobs
	eqLoKnob.setBounds((getWidth() / 8) - 3 * 100 / 4, ((getHeight() / 4) * 1) - 100 / 2, 100, 100);
	eqHiKnob.setBounds((getWidth() / 8) - 3 * 100 / 4, ((getHeight() / 4) * 3) - 100 / 2, 100, 100);

	thresholdLowKnob.setBounds(((getWidth() / 8) * 2), ((getHeight() / 4) * 1) - 100 / 2, 100, 100);
	attackLowKnob.setBounds(((getWidth() / 8) * 2) - (100 / 2), ((getHeight() / 4) * 2) - 100 / 2, 100, 100);
	releaseLowKnob.setBounds(((getWidth() / 8) * 3) - (100 / 2), ((getHeight() / 4) * 2) - 100 / 2, 100, 100);
	ratioLowKnob.setBounds(((getWidth() / 8) * 2) - (100 / 2), ((getHeight() / 4) * 3) - 100 / 2, 100, 100);
	gainLowKnob.setBounds(((getWidth() / 8) * 3) - (100 / 2), ((getHeight() / 4) * 3) - 100 / 2, 100, 100);

	thresholdMidKnob.setBounds(((getWidth() / 8) * 4), ((getHeight() / 4) * 1) - 100 / 2, 100, 100);
	attackMidKnob.setBounds(((getWidth() / 8) * 4) - (100 / 2), ((getHeight() / 4) * 2) - 100 / 2, 100, 100);
	releaseMidKnob.setBounds(((getWidth() / 8) * 5) - (100 / 2), ((getHeight() / 4) * 2) - 100 / 2, 100, 100);
	ratioMidKnob.setBounds(((getWidth() / 8) * 4) - (100 / 2), ((getHeight() / 4) * 3) - 100 / 2, 100, 100);
	gainMidKnob.setBounds(((getWidth() / 8) * 5) - (100 / 2), ((getHeight() / 4) * 3) - 100 / 2, 100, 100);

	thresholdHighKnob.setBounds(((getWidth() / 8) * 6), ((getHeight() / 4) * 1) - 100 / 2, 100, 100);
	attackHighKnob.setBounds(((getWidth() / 8) * 6) - (100 / 2), ((getHeight() / 4) * 2) - 100 / 2, 100, 100);
	releaseHighKnob.setBounds(((getWidth() / 8) * 7) - (100 / 2), ((getHeight() / 4) * 2) - 100 / 2, 100, 100);
	ratioHighKnob.setBounds(((getWidth() / 8) * 6) - (100 / 2), ((getHeight() / 4) * 3) - 100 / 2, 100, 100);
	gainHighKnob.setBounds(((getWidth() / 8) * 7) - (100 / 2), ((getHeight() / 4) * 3) - 100 / 2, 100, 100);
}
