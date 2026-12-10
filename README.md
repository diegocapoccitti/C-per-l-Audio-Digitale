# Programmare il suono – Esempi del libro

Codice sorgente degli esempi e delle soluzioni degli esercizi del libro
**"Programmare il suono: Creazione di Effetti Audio con C++, JUCE e MaxMSP (Gen~/RNBO~)"**
di Diego Capoccitti.

Nel libro ogni esempio è indicato con un riferimento del tipo `(GitHub: Capitolo7/Esempio7a/)`,
che corrisponde al percorso della cartella in questa repository.

## Contenuto

| Cartella | Contenuto | Requisiti |
|---|---|---|
| `Capitolo2/` | Esempi 2a–2y: basi del C++ (file `.h`, l'Esempio 2h è un piccolo progetto con più file) | Compilatore C++ |
| `Capitolo3/` | Esempi 3a–3h: programmazione a oggetti | Compilatore C++ |
| `Capitolo5/` | Esempio 5a (plugin "TEST"), soluzioni degli Esercizi 5.1–5.3 | JUCE + Projucer |
| `Capitolo6/` | Esempio 6a (parametri e APVTS), soluzioni degli Esercizi 6.1–6.3 | JUCE + Projucer |
| `Capitolo7/` | Esempi 7a–7g (controlli grafici, animazione, GUI del plugin "TEST"), soluzioni degli Esercizi 7.1–7.3 | JUCE + Projucer |
| `Capitolo8/` | Patch 8a (gen~) e 8b (rnbo~), Esempi 8a–8d (integrazione gen~ e rnbo~ in JUCE) | JUCE, Max 8/9 |
| `Capitolo9/` | Esempi 9a–9f: programmare con l'intelligenza artificiale (test, revisione del codice, documentazione) | Compilatore C++ (9a–9d), JUCE (9e) |
| `Capitolo10/` | Patch 10a (filtro biquadratico gen~), Patch 10b (compressore rnbo~), Esempi 10a–10c (plugin ChannelStrip) | JUCE, Max |

Il Capitolo 1 (teoria) e il Capitolo 4 (installazione di JUCE e Projucer) non hanno esempi di codice.
La Patch 10b corrisponde all'esempio `simple-compressor.maxpat` distribuito con Max (Help → Examples).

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
