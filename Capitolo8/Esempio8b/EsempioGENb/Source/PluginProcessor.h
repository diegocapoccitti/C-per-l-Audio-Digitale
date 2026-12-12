/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "GenExport/GenHandler.h"

//==============================================================================
/**
*/
class EsempioGENAudioProcessor  : public juce::AudioProcessor, public juce::AudioProcessorValueTreeState::Listener
{
public:
    //==============================================================================
    EsempioGENAudioProcessor();
    ~EsempioGENAudioProcessor() override;
    
    // Dichiarazione dell’APVTS
    juce::AudioProcessorValueTreeState parameters;
    
    //dichiarazione funzione del Listener
    void parameterChanged(const juce::String& parameterID, float     newValue) override;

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

private:
    //funzione per creare parametri
    juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    
    GenHandler genObj;
    
    //Valori dei parametri, scritti da parameterChanged() e letti nel thread audio
    std::atomic<float> damp { 0.25f };
    std::atomic<float> wetdry { 0.5f };
    std::atomic<float> delayTime { 1000.0f };
    std::atomic<bool> paramsChanged { true };
    
    //Indici dei parametri nella patch gen~, ricavati in prepareToPlay()
    int dampIndex = 0;
    int wetdryIndex = 0;
    int delayIndex = 0;
    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (EsempioGENAudioProcessor)
};
