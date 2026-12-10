// Capitolo 9 - Esempio 9e
// ATTENZIONE: questo codice CONTIENE ERRORI VOLUTI.
// È una tipica risposta di un assistente IA alla richiesta:
//   "Scrivi il processBlock del plugin TEST che applichi il parametro gain in dB
//    e calcoli il livello di uscita per il meter."
// Esercizio: trovare gli errori prima di leggere la versione corretta
// (processBlock_corretto.cpp). Nel libro gli errori sono commentati nel paragrafo 9.8.

void TESTAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    std::lock_guard<std::mutex> lock (guiMutex);

    std::vector<float> temp (buffer.getNumSamples());

    float level = *parameters.getRawParameterValue ("gain");

    for (int channel = 0; channel < 2; ++channel)
    {
        auto* data = buffer.getWritePointer (channel);

        for (int i = 0; i < buffer.getNumSamples(); ++i)
        {
            float mult = std::pow (10.0f, level / 10.0f);
            temp[i] = data[i] * mult;
            data[i] = temp[i];
        }
    }

    DBG ("Livello applicato: " << level << " dB");

    buffer.normalise();

    outputLevel = buffer.getMagnitude (0, buffer.getNumSamples());
}
