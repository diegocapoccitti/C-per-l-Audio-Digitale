// Capitolo 9 - Esempio 9e
// Versione corretta e verificata del processBlock proposto dall'IA.
// È la stessa soluzione della seconda versione del plugin "TEST" (Capitolo 6, Esempio6b, paragrafo 6.4):
// listener, std::atomic e rampa.
//
// In PluginProcessor.h (sezione privata):
//     std::atomic<float> targetGain { 1.0f };            // scritto in parameterChanged(), letto nel thread audio
//     juce::SmoothedValue<float> gainSmoothed;           // rampa contro lo "zipper noise" (paragrafo 6.4)
//     std::atomic<float> outputLevel { 0.0f };           // letto dall'editor per il meter (Capitolo 7)

void TESTAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    juce::ignoreUnused (samplesPerBlock);
    gainSmoothed.reset (sampleRate, 0.02);                          // rampa di 20 ms
    gainSmoothed.setCurrentAndTargetValue (targetGain.load());
}

void TESTAudioProcessor::parameterChanged (const juce::String& parameterID, float newValue)
{
    if (parameterID == "gain")
        targetGain.store (juce::Decibels::decibelsToGain (newValue));  // 10^(dB/20), calcolato una sola volta
}

void TESTAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused (midiMessages);
    juce::ScopedNoDenormals noDenormals;

    const int numSamples = buffer.getNumSamples();

    // Nessun lock, nessuna allocazione, nessuna stampa: solo calcolo.
    gainSmoothed.setTargetValue (targetGain.load());

    const float guadagnoIniziale = gainSmoothed.getCurrentValue();
    const float guadagnoFinale   = gainSmoothed.skip (numSamples);

    // applyGain/applyGainRamp lavorano su TUTTI i canali presenti nel buffer
    if (guadagnoIniziale == guadagnoFinale)
        buffer.applyGain (guadagnoFinale);
    else
        buffer.applyGainRamp (0, numSamples, guadagnoIniziale, guadagnoFinale);

    outputLevel.store (buffer.getMagnitude (0, numSamples));
}
