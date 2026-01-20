# Multiband Compressor - JUCE Audio Plugin

A 3-band compressor with crossover filters for independent processing of low, mid, and high frequency bands.

## Features
- **3-Band Processing**: Independent compression on low, mid, and high frequency bands
- **4th Order Butterworth Filters**: Clean crossover points with minimal phase distortion
- **Complete Parameter Control**: Threshold, ratio, attack, release, and makeup gain per band
- **Real-time Processing**: Efficient DSP implementation for low latency
- **Intuitive UI**: Clear layout with rotary controls for all parameters

## Project Structure
MultibandCompressor/
├── Source/
│ ├── PluginProcessor.h
│ ├── PluginProcessor.cpp
│ ├── PluginEditor.h
│ ├── PluginEditor.cpp
│ ├── Compressor.h
│ ├── Compressor.cpp
│ └── JuceLibraryCode/

text

## Building

### Requirements
- [JUCE Framework](https://github.com/juce-framework/JUCE)
- Projucer (JUCE's project manager)

### Steps
1. Clone this repository:
   ```bash
   git clone https://github.com/ozghn/MultibandCompressor.git
Open the .jucer file in Projucer

Export to your preferred IDE (Xcode, Visual Studio, etc.)

Build the plugin

Parameters
Crossover Filters
Low Filter: 150Hz - 600Hz (sets low/mid crossover)

High Filter: 1000Hz - 5000Hz (sets mid/high crossover)

Per-Band Compression Controls (Low/Mid/High)
Threshold: -80dB to 0dB

Ratio: 1:1 to 50:1

Attack: 5ms - 100ms

Release: 5ms - 100ms

Makeup Gain: -20dB to +20dB

Technical Implementation
Crossover Design
4th Order Butterworth Filters: 24dB/octave slopes

Parallel Processing: Each band processed independently

Linear Phase: Minimal phase distortion at crossover points

Compressor Algorithm
Level Detection: Peak detection with logarithmic conversion

Gain Computer: Applies compression curve based on threshold and ratio

Ballistics: Smoothing with attack/release time constants

Makeup Gain: Applies final gain compensation

Compatibility
DAWs: Ableton Live, Logic Pro, FL Studio, Reaper, Cubase, etc.

Operating Systems: macOS 10.7+, Windows 7+, Linux

Plugin Formats: VST2, VST3, AU

JUCE Version: Likely JUCE 5 or 6 (based on code style)

License
This project is available for personal and educational use. Commercial use may require additional licensing.

Acknowledgments
JUCE framework by ROLI Ltd.

DSP concepts based on standard audio engineering principles

Butterworth filter implementation using JUCE's IIRFilter class

Note: This is a legacy JUCE project. For best results, use with JUCE 5 or 6 and export through Projucer.