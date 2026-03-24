/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
WahWahFinalAudioProcessor::WahWahFinalAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       )
#endif
{
    //am preluat valorile din MATLAB: fwah = 3, mix = 0.9, Q = 2.5
    
    addParameter(speedParam = new juce::AudioParameterFloat("speed", "LFO", 0.1f, 10.0f, 3.0f));
    addParameter(mixParam   = new juce::AudioParameterFloat("mix",   "Mix",       0.0f, 1.0f,  0.9f));
    addParameter(qParam     = new juce::AudioParameterFloat("q",     "Resonance", 0.1f, 5.0f,  2.5f));
}

WahWahFinalAudioProcessor::~WahWahFinalAudioProcessor()
{
}

//==============================================================================
const juce::String WahWahFinalAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool WahWahFinalAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool WahWahFinalAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool WahWahFinalAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double WahWahFinalAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int WahWahFinalAudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int WahWahFinalAudioProcessor::getCurrentProgram()
{
    return 0;
}

void WahWahFinalAudioProcessor::setCurrentProgram (int index)
{
}

const juce::String WahWahFinalAudioProcessor::getProgramName (int index)
{
    return {};
}

void WahWahFinalAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}

//==============================================================================

//RESETAREA MEMORIEI

void WahWahFinalAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    //Memorie separata pentru canalele stereo (Stanga si dreapta)
    filters.resize(getTotalNumInputChannels());
    
    //MATLAB: w1 = 0; w2 = 0;
    for(auto& f : filters){
        f.w1 = 0.0f;
        f.w2 = 0.0f;
        f.lfoPhase = 0.0f;
    }
}

void WahWahFinalAudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool WahWahFinalAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    // This is the place where you check if the layout is supported.
    // In this template code we only support mono or stereo.
    // Some plugin hosts, such as certain GarageBand versions, will only
    // load plugins that support stereo bus layouts.
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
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

void WahWahFinalAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());
   
    float currentSpeed = *speedParam;
    float currentMix = *mixParam;
    float currentQ = *qParam;
    
    float fmin = 400.0f;
    float fmax = 2200.0f;
    float fs = (float)getSampleRate();
    
    for (int channel = 0; channel < totalNumInputChannels; ++channel)
    {
        auto* channelData = buffer.getWritePointer (channel);
        WahState& state = filters[channel];
        
        for(int sample = 0; sample < buffer.getNumSamples(); ++sample){
            float x = channelData[sample];
            
            //LFO LOGIC (vectorul t din MATLAB)
            
            float phaseInc = (2.0f * juce::MathConstants<float>::pi * currentSpeed) /fs;
            state.lfoPhase += phaseInc;
            
            if (state.lfoPhase >= 2.0f * juce::MathConstants<float>::pi)
                state.lfoPhase -= 2.0f * juce::MathConstants<float>::pi;
                
            float lfoValue = 0.5f + 0.5f * std::sin(state.lfoPhase);
            
            //CALCUL FRECVENTA
            
            float fc = fmin + (fmax - fmin) * lfoValue;
            
            //Coeficienti Filtru BandPass
            
            float omega = 2.0f * juce::MathConstants<float>::pi * fc / fs;
            float sn = std::sin(omega);
            float cs = std::cos(omega);
            float alpha = sn / (2.0f * currentQ);
            
            float b0 = alpha;
            float b2 = -alpha;
            float a0 = 1.0f + alpha;
            float a1 = -2.0f * cs;
            float a2 = 1.0f - alpha;
            
            float inv_a0 = 1.0f / a0;
            
            float v = x - (a1 * inv_a0) * state.w1 - (a2 * inv_a0) * state.w2;
            
            float yf = (b0 * inv_a0) * v + (b2 * inv_a0) * state.w2;
            
            state.w2 = state.w1;
            state.w1 = v;
            
            channelData[sample] = currentMix * yf + (1.0f - currentMix) * x;
            
        }
    }
}

//==============================================================================
bool WahWahFinalAudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* WahWahFinalAudioProcessor::createEditor()
{
    return new WahWahFinalAudioProcessorEditor (*this);
}

//==============================================================================
void WahWahFinalAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{}

void WahWahFinalAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new WahWahFinalAudioProcessor();
}
