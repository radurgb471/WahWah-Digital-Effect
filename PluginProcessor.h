/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#pragma once
#include <JuceHeader.h>
#include <vector>
#include <cmath>

//==============================================================================
/**
*/

struct WahState {
    float w1 = 0.0f; //Memorie Filtru 1
    float w2 = 0.0f; //Memorie Filtru 2
    float lfoPhase = 0.0f; //vectorul 't' din MATLAB
};

class WahWahFinalAudioProcessor  : public juce::AudioProcessor
{
public:
    //==============================================================================
    WahWahFinalAudioProcessor();
    ~WahWahFinalAudioProcessor() override;

    //==============================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

   #ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
   #endif

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    //==============================================================================
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    //==============================================================================
    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    //==============================================================================
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    //==============================================================================
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;
    
public:

    juce::AudioParameterFloat* speedParam; //frecventa Wah
    juce::AudioParameterFloat* mixParam; //mix 
    juce::AudioParameterFloat* qParam; //Q
    
    std::vector<WahState> filters;
    

private:
    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (WahWahFinalAudioProcessor)
};
