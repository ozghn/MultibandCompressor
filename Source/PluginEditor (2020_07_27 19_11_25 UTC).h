//==============================================================================
/**
*/
class MultibandCompressorAudioProcessorEditor : public AudioProcessorEditor
{
public:
	MultibandCompressorAudioProcessorEditor(MultibandCompressorAudioProcessor&);
	~MultibandCompressorAudioProcessorEditor();

	//==============================================================================
	void paint(Graphics&) override;
	void resized() override;

private:


	//Create sliders for parameters
	Slider eqLoKnob;
	Slider eqHiKnob;

	Slider thresholdLowKnob;
	Slider ratioLowKnob;
	Slider gainLowKnob;
	Slider attackLowKnob;
	Slider releaseLowKnob;

	Slider thresholdMidKnob;
	Slider ratioMidKnob;
	Slider gainMidKnob;
	Slider attackMidKnob;
	Slider releaseMidKnob;

	Slider thresholdHighKnob;
	Slider ratioHighKnob;
	Slider gainHighKnob;
	Slider attackHighKnob;
	Slider releaseHighKnob;

	//Create Slider Attachments

	std::unique_ptr<AudioProcessorValueTreeState::SliderAttachment> eqLoValue;			//Creates an xml file with value and allows you to create and save presets
	std::unique_ptr<AudioProcessorValueTreeState::SliderAttachment> eqHiValue;

	std::unique_ptr<AudioProcessorValueTreeState::SliderAttachment> thresholdLowValue;
	std::unique_ptr<AudioProcessorValueTreeState::SliderAttachment> ratioLowValue;
	std::unique_ptr<AudioProcessorValueTreeState::SliderAttachment> gainLowValue;
	std::unique_ptr<AudioProcessorValueTreeState::SliderAttachment> attackLowValue;
	std::unique_ptr<AudioProcessorValueTreeState::SliderAttachment> releaseLowValue;

	std::unique_ptr<AudioProcessorValueTreeState::SliderAttachment> thresholdMidValue;
	std::unique_ptr<AudioProcessorValueTreeState::SliderAttachment> ratioMidValue;
	std::unique_ptr<AudioProcessorValueTreeState::SliderAttachment> gainMidValue;
	std::unique_ptr<AudioProcessorValueTreeState::SliderAttachment> attackMidValue;
	std::unique_ptr<AudioProcessorValueTreeState::SliderAttachment> releaseMidValue;

	std::unique_ptr<AudioProcessorValueTreeState::SliderAttachment> thresholdHighValue;
	std::unique_ptr<AudioProcessorValueTreeState::SliderAttachment> ratioHighValue;
	std::unique_ptr<AudioProcessorValueTreeState::SliderAttachment> gainHighValue;
	std::unique_ptr<AudioProcessorValueTreeState::SliderAttachment> attackHighValue;
	std::unique_ptr<AudioProcessorValueTreeState::SliderAttachment> releaseHighValue;

	// This reference is provided as a quick way for your editor to
	// access the processor object that created it.
	MultibandCompressorAudioProcessor& processor;

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MultibandCompressorAudioProcessorEditor)
};
