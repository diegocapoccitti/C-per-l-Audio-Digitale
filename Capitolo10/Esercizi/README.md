# Capitolo 10, esercizi pratici (paragrafo 10.10)

Soluzioni dei primi due esercizi, entrambe ricavate dal ChannelStrip completo dell'Esempio 10c.

| Cartella | Esercizio |
|---|---|
| `Esercizio1/ChannelStripFade/` | Bypass con dissolvenza incrociata di 20 ms, senza allocazioni nel thread audio |
| `Esercizio2/ChannelStripDsp/` | Equalizzatore con i filtri IIR del modulo `juce_dsp` al posto dei tre oggetti gen~ (non servono più la cartella `GENExport` né la macro `GENLIB_USE_FLOAT32`) |

La soluzione dell'Esercizio 3 (validazione con pluginval al livello 10) è nel libro.

Entrambi i progetti sono stati compilati il 12 dicembre 2026 con JUCE 9.0.4 e Xcode 27 e superano
pluginval 1.0.4 al livello 5 e al livello 10 (frequenze di campionamento da 44,1 a 192 kHz, blocchi da
32 a 2048 campioni).
