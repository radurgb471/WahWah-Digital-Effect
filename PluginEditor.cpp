/*
  ==============================================================================
    This file contains the basic framework code for a JUCE plugin editor.
  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
WahWahFinalAudioProcessorEditor::WahWahFinalAudioProcessorEditor (WahWahFinalAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    //Slider Viteza
    addAndMakeVisible(speedSlider);
    speedSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    speedSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    speedSlider.setRange(0.1, 10.0);
    speedSlider.setValue(*audioProcessor.speedParam);
    speedSlider.addListener(this);

    //Slider Mix
    addAndMakeVisible(mixSlider);
    mixSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    mixSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    mixSlider.setRange(0.0, 1.0);
    mixSlider.setValue(*audioProcessor.mixParam);
    mixSlider.addListener(this);

    //Slider Q
    addAndMakeVisible(qSlider);
    qSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    qSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    qSlider.setRange(0.1, 5.0);
    qSlider.setValue(*audioProcessor.qParam);
    qSlider.addListener(this);

    setSize (400, 300);
}

WahWahFinalAudioProcessorEditor::~WahWahFinalAudioProcessorEditor()
{
}

//==============================================================================
void WahWahFinalAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colours::black);
    g.setColour (juce::Colours::white);
    g.setFont (juce::FontOptions (15.0f));
    
    g.drawText("Speed", 50, 40, 100, 20, juce::Justification::centred);
    g.drawText("Mix", 150, 40, 100, 20, juce::Justification::centred);
    g.drawText("Q", 250, 40, 100, 20, juce::Justification::centred);
}

void WahWahFinalAudioProcessorEditor::resized()
{

    speedSlider.setBounds(50, 60, 100, 100);
    mixSlider.setBounds(150, 60, 100, 100);
    qSlider.setBounds(250, 60, 100, 100);
}

void WahWahFinalAudioProcessorEditor::sliderValueChanged(juce::Slider* slider)
{
    if (slider == &speedSlider)
    {
        *audioProcessor.speedParam = (float)slider->getValue();
    }
    else if (slider == &mixSlider)
    {
        *audioProcessor.mixParam = (float)slider->getValue();
    }
    else if (slider == &qSlider)
    {
        *audioProcessor.qParam = (float)slider->getValue();
    }
}
