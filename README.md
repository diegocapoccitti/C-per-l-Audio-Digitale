# Programmare il suono. Esempi del libro

Codice sorgente degli esempi e delle soluzioni degli esercizi del libro
**"Programmare il suono. Creazione di effetti audio con C++, JUCE e Max/MSP (gen~/rnbo~)"**
di Diego Capoccitti.

Nel libro ogni esempio è indicato con un riferimento del tipo `(GitHub: Capitolo7/Esempio7a/)`,
che corrisponde al percorso della cartella in questa repository.

## Contenuto

| Cartella | Contenuto | Requisiti |
|---|---|---|
| `Capitolo2/` | Esempi 2a–2y: basi del C++ (file `.h`, l'Esempio 2h è un piccolo progetto con più file) | Compilatore C++ |
| `Capitolo3/` | Esempi 3a–3h: programmazione a oggetti | Compilatore C++ |
| `Capitolo5/` | Esempio 5a (plugin "TEST"), soluzioni degli Esercizi 5.1–5.3 | JUCE + Projucer |
| `Capitolo6/` | Esempio 6a (parametri e APVTS), Esempio 6b (listener e `std::atomic`), soluzioni degli Esercizi 6.1–6.3 | JUCE + Projucer |
| `Capitolo7/` | Esempi 7a–7g (controlli grafici, animazione, GUI del plugin "TEST"), soluzioni degli Esercizi 7.1–7.3 | JUCE + Projucer |
| `Capitolo8/` | Patch 8a (gen~) e 8b (rnbo~), Esempi 8a–8d (integrazione gen~ e rnbo~ in JUCE) | JUCE, Max 9 |
| `Capitolo9/` | Esempi 9a–9f: programmare con l'intelligenza artificiale (test, revisione del codice, documentazione) | Compilatore C++ (9a–9d), JUCE (9e), documenti Markdown (9f) |
| `Capitolo10/` | Patch 10a (filtro biquadratico gen~), Patch 10b (compressore rnbo~), Esempi 10a–10c (plugin ChannelStrip) | JUCE, Max |

Il Capitolo 1 (teoria) e il Capitolo 4 (installazione di JUCE e Projucer) non hanno esempi di codice.
Le soluzioni degli esercizi dei paragrafi 1.6, 4.8 e 8.7 sono riportate per intero nel libro.
La Patch 10b corrisponde all'esempio `simple-compressor.maxpat` distribuito con Max (Help → Examples).

## Versioni del software
Gli esempi sono stati compilati e verificati l'11 dicembre 2026 su macOS con JUCE 9.0.4 (progetti
generati con Projucer, standard C++17), Xcode 27 e Max 9.1.2; il codice di rnbo~ è stato esportato con
RNBO 1.3.3. I progetti dei plugin usano anche il modulo `juce_audio_processors_headless`, richiesto da
JUCE 9: aprendo con Projucer un progetto creato con una versione precedente, conviene accettare la
proposta di aggiungere i moduli mancanti.

## Come aprire i progetti JUCE
1. Aprire il file `.jucer` con **Projucer** (incluso in JUCE).
2. Controllare in *Modules* il percorso della cartella `modules` di JUCE installata sul proprio computer.
3. Fare clic su *Save Project and Open in IDE* (Xcode o Visual Studio) e compilare.

Le cartelle `Builds/` e `JuceLibraryCode/` vengono rigenerate da Projucer e non sono incluse nella repository.

## Come compilare gli esempi del Capitolo 9 (senza JUCE)
```
cd Capitolo9/Esempio9a
g++ -std=c++17 test_DecibelUtils.cpp -o test_db && ./test_db
```
Le istruzioni per ciascun esempio sono nel commento iniziale dei file e in `Capitolo9/README.md`.

## Segnalazioni
Commenti, segnalazioni di errori e suggerimenti: info@diegocapoccitti.it
