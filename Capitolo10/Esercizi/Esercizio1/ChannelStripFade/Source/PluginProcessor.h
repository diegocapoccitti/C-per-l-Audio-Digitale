/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "RNBO_CodeHandler.h"
#include "GENExport/GenHandler.h"

//==============================================================================
/**
*/
class ChannelStripAudioProcessor  : public juce::AudioProcessor, public juce::AudioProcessorValueTreeState::Listener
{
public:
    //==============================================================================
    ChannelStripAudioProcessor();
    ~ChannelStripAudioProcessor() override;
    
    // Dichiarazione dell’APVTS
    juce::AudioProcessorValueTreeState parameters;
    
    //dichiarazione funzione del Listener
    void parameterChanged(const juce::String& parameterID, float     newValue) override;
    
    //==============================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;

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
    
    float getAndResetPeakLevelIn()
    {
        //Legge il picco e lo azzera in un'unica operazione atomica
        return peakLevelIn.exchange(0.f);
    }
    
    float getAndResetPeakLevelOut()
    {
        return peakLevelOut.exchange(0.f);
    }

private:
    //funzione per creare parametri
    juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    void updateAllParameters();
    
    //Ricalcolo dei coefficienti dei filtri (nel thread audio)
    void updateHighPass();
    void updateBell();
    void updateLowPass();
    
    //Variabili patch di gen~ e rnbo~
    GenHandler hpObj, bellObj, lpObj;
    RNBOcodeHandler compressorObj;
    
    //Filtri da ricalcolare: scritti in parameterChanged(), letti in processBlock()
    std::atomic<bool> hpChanged   { true };
    std::atomic<bool> bellChanged { true };
    std::atomic<bool> lpChanged   { true };
    
    //Bypass e Gain, condivisi tra thread
    std::atomic<bool> bypassVal { false };
    std::atomic<float> gainVal  { 1.0f };
    
    //Rampa del guadagno d'uscita (usata solo nel thread audio)
    juce::SmoothedValue<float> gainSmoothed;
    
    //Dissolvenza del bypass: 0 = segnale elaborato, 1 = segnale originale (usata solo nel thread audio)
    juce::SmoothedValue<float> bypassMix;
    //Copia del segnale originale durante la dissolvenza, allocata in prepareToPlay()
    juce::AudioBuffer<float> dryBuffer;
    
    //Variabili picchi thread-safe
    std::atomic<float> peakLevelIn { 0.0f };
    std::atomic<float> peakLevelOut { 0.0f };
    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ChannelStripAudioProcessor)
};
