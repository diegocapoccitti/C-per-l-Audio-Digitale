/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
TESTAudioProcessor::TESTAudioProcessor()
         : AudioProcessor (BusesProperties()
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true) ),
                     parameters(*this, nullptr, juce::Identifier("PARAMS"), createParameterLayout())
                           
{
    // Il puntatore al valore del parametro si chiede una volta sola
    gainParam = parameters.getRawParameterValue("gain");
}

TESTAudioProcessor::~TESTAudioProcessor()
{
}

juce::AudioProcessorValueTreeState::ParameterLayout TESTAudioProcessor::createParameterLayout()
{
   // creiamo un vettore di unique_ptr<RangedAudioParameter>
   std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

   // Definizione del parametro di Gain
params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("gain", 1), "Gain", -60.0f, 12.0f, 0.f));

   return { params.begin(), params.end() };
}

//==============================================================================
const juce::String TESTAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool TESTAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool TESTAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool TESTAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double TESTAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int TESTAudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int TESTAudioProcessor::getCurrentProgram()
{
    return 0;
}

void TESTAudioProcessor::setCurrentProgram (int index)
{
}

const juce::String TESTAudioProcessor::getProgramName (int index)
{
    return {};
}

void TESTAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}

//==============================================================================
void TESTAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    juce::ignoreUnused (samplesPerBlock);
    // Rampa di 20 ms tra un valore del guadagno e il successivo
    gainSmoothed.reset (sampleRate, 0.02);
    // Il guadagno parte dal valore attuale del parametro, senza rampa
    gainSmoothed.setCurrentAndTargetValue (juce::Decibels::decibelsToGain (gainParam->load()));
}

void TESTAudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool TESTAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    // Verifica che l'input e l'output abbiano entrambi esattamente due canali (stereo)
    const bool isStereoInput = (layouts.getMainInputChannelSet() == juce::AudioChannelSet::stereo());
    const bool isStereoOutput = (layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo());

    // Restituisce true solo se entrambi i bus sono stereo
    return isStereoInput && isStereoOutput;
}
#endif

void TESTAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    // Ottieni il numero di canali e di campioni nel buffer
    const int numChannels = buffer.getNumChannels();
    const int numSamples = buffer.getNumSamples();

    // Lettura atomica del parametro (in dB) e conversione in guadagno lineare (10^(dB/20)):
    // è il nuovo valore di arrivo della rampa
    gainSmoothed.setTargetValue (juce::Decibels::decibelsToGain (gainParam->load()));

    // La rampa avanza di un passo per campione, uguale per tutti i canali:
    // per questo il ciclo sui campioni è quello esterno
    for (int sample = 0; sample < numSamples; ++sample)
    {
        const float mult = gainSmoothed.getNextValue();

        for (int channel = 0; channel < numChannels; ++channel)
            buffer.getWritePointer (channel)[sample] *= mult;
    }

    // Calcola il picco di uscita per il meter
    float peak = 0.0f;
    for (int channel = 0; channel < numChannels; ++channel)
    {
        const float* channelData = buffer.getReadPointer(channel);
        for (int sample = 0; sample < numSamples; ++sample)
            peak = std::max(peak, std::abs(channelData[sample]));
    }

    // Converte il picco in dB e lo salva atomicamente (letto dall'editor ogni ~30 ms)
    const float dB = (peak > 0.0f) ? 20.0f * std::log10(peak) : -60.0f;
    outputLevelDb.store(dB);
}

//==============================================================================
bool TESTAudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* TESTAudioProcessor::createEditor()
{
    return new TESTAudioProcessorEditor(*this);
}

//==============================================================================
void TESTAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    std::unique_ptr<juce::XmlElement> xml(parameters.copyState().createXml());
    copyXmlToBinary(*xml, destData);
}

void TESTAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes));
    if (xml != nullptr && xml->hasTagName(parameters.state.getType()))
    {
        parameters.replaceState(juce::ValueTree::fromXml(*xml));
    }
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new TESTAudioProcessor();
}
