/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

//==============================================================================
/**
*/
class WahWahFinalAudioProcessorEditor  : public juce::AudioProcessorEditor,
                                         private juce::Slider::Listener
{
public:
    WahWahFinalAudioProcessorEditor (WahWahFinalAudioProcessor&);
    ~WahWahFinalAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;
    
    void sliderValueChanged (juce::Slider* slider) override;

private:
    WahWahFinalAudioProcessor& audioProcessor;

    juce::Slider speedSlider;
    juce::Slider mixSlider;
    juce::Slider qSlider;

    juce::Label speedLabel;
    juce::Label mixLabel;
    juce::Label qLabel;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (WahWahFinalAudioProcessorEditor)
};
