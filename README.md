# Programmare il suono. Esempi del libro

Codice sorgente degli esempi e delle soluzioni degli esercizi del libro
**"Programmare il suono. Creazione di effetti audio con C++, JUCE e Max/MSP (gen~/rnbo~)"**
di Diego Capoccitti.

Nel libro ogni esempio è indicato con un riferimento del tipo `(GitHub: Capitolo7/Esempio7a/)`,
che corrisponde al percorso della cartella in questa repository.

## Contenuto

| Cartella | Contenuto | Requisiti |
|---|---|---|
| `Capitolo2/` | Esempi 2a–2z: basi del C++ (un file `.cpp` per esempio; l'Esempio 2h è un piccolo progetto con più file; l'Esempio 2z, aggiunto per ultimo, accompagna il sottoparagrafo "Operatori e costanti" del 2.5) | Compilatore C++ |
| `Capitolo3/` | Esempi 3a–3h: programmazione a oggetti; Esempio 3i: mini-progetto che applica guadagno e fade a un file WAV | Compilatore C++ |
| `Capitolo5/` | Esempio 5a (plugin "TEST"), soluzioni degli Esercizi 5.1–5.3 | JUCE + Projucer |
| `Capitolo6/` | Esempio 6a (parametri e APVTS), Esempio 6b (listener e `std::atomic`), soluzioni degli Esercizi 6.1–6.3 | JUCE + Projucer |
| `Capitolo7/` | Esempi 7a–7g (controlli grafici, animazione, GUI del plugin "TEST"), soluzioni degli Esercizi 7.1–7.3 | JUCE + Projucer |
| `Capitolo8/` | Patch 8a (gen~) e 8b (rnbo~), Esempi 8a–8d (integrazione gen~ e rnbo~ in JUCE) | JUCE, Max 9 |
| `Capitolo9/` | Esempi 9a–9f: programmare con l'intelligenza artificiale (test, revisione del codice, documentazione) | Compilatore C++ (9a–9d), JUCE (9e), documenti Markdown (9f) |
| `Capitolo10/` | Patch 10a (filtro biquadratico gen~), Patch 10b (compressore rnbo~), Esempi 10a–10c (plugin ChannelStrip), soluzioni degli esercizi 1 e 2 del paragrafo 10.10 (cartella `Esercizi`) | JUCE, Max |

Il Capitolo 1 (teoria) e il Capitolo 4 (installazione di JUCE e Projucer) non hanno esempi di codice.
Le soluzioni degli esercizi del paragrafo 2.11 sono gli Esempi 2w, 2x e 2y; quella del paragrafo 3.7 è l'Esempio 3h.
Le soluzioni degli esercizi dei paragrafi 1.6, 4.8 e 8.7 e dell'esercizio 3 del paragrafo 10.10 sono riportate per intero nel libro;
gli esercizi del paragrafo 9.11 si svolgono con un assistente IA e non hanno una soluzione unica.
La Patch 10b corrisponde all'esempio `simple-compressor.maxpat` distribuito con Max (Help → Examples).

## Corrispondenza tra cartelle e paragrafi del libro

| Capitolo | Cartelle e paragrafi |
|---|---|
| 2 | 2a e 2b: 2.4; 2c–2f e 2z: 2.5; 2g: 2.6; 2h e 2i–2p: 2.7; 2q–2t: 2.8; 2u e 2v: 2.9; 2w, 2x e 2y: 2.11 (soluzioni degli esercizi) |
| 3 | 3a, 3b e 3c: 3.1; 3d e 3e: 3.3; 3f: 3.4; 3g: 3.5; 3i: 3.6 (mini-progetto WAV); 3h: 3.7 (soluzione dell'esercizio) |
| 5 | Esempio5a: 5.5; Esercizio5.1–5.3: 5.6 |
| 6 | Esempio6a ed Esempio6b: 6.4; Esercizio6.1–6.3: 6.7 |
| 7 | Esempio7a–7e: 7.2; Esempio7f: 7.4; Esempio7g: 7.6; Esercizio7.1–7.3: 7.7 |
| 8 | Patch8a: 8.2; Esempio8a ed Esempio8b: 8.3; Patch8b: 8.4; Esempio8c ed Esempio8d: 8.5 |
| 9 | vedi `Capitolo9/README.md` |
| 10 | Patch10a e Patch10b: 10.1; Esempio10a: 10.3; Esempio10b: 10.7; Esempio10c: 10.9; Esercizi/Esercizio1 ed Esercizio2: 10.10 |

## Versioni del software
Gli esempi sono stati compilati e verificati il 12 dicembre 2026 su macOS con JUCE 9.0.4 (progetti
generati con Projucer, standard C++17), Xcode 27 e Max 9.1.2; il codice di rnbo~ è stato esportato con
RNBO 1.3.3. I progetti dei plugin usano anche il modulo `juce_audio_processors_headless`, richiesto da
JUCE 9: aprendo con Projucer un progetto creato con una versione precedente, conviene accettare la
proposta di aggiungere i moduli mancanti.

## Come aprire i progetti JUCE
1. Aprire il file `.jucer` con **Projucer** (incluso in JUCE).
2. Controllare in *Modules* il percorso della cartella `modules` di JUCE installata sul proprio computer.
3. Fare clic su *Save Project and Open in IDE* (Xcode o Visual Studio) e compilare.

Le cartelle `Builds/` e `JuceLibraryCode/` vengono rigenerate da Projucer e non sono incluse nella repository.

### Nomi e codici dei plugin
Nel libro alcuni progetti hanno lo stesso nome in più capitoli (per esempio "TEST" nei Capitoli 5–7,
"EsempioGEN" e "EsempioRNBO" nel Capitolo 8, "ChannelStrip" nel Capitolo 10). Nella repository ogni
progetto ha invece un nome, un Plugin Code e un bundle ID propri, così più esempi possono essere
installati insieme senza che un plugin ne sostituisca un altro nella DAW (paragrafo 4.8, esercizio 1).
Il nome del progetto è quello della cartella o del file `.jucer` (`TEST_5a`, `TEST_6a`, `TEST_6b`,
`Esercizio1a`, `EsempioGENa`, `ChannelStrip_a`…); le versioni finali conservano il nome usato nel libro
(`TEST` nell'Esempio 7g, `ChannelStrip` nell'Esempio 10c). Tutti i progetti hanno come produttore
"Diego Capoccitti" con Plugin Manufacturer Code `Dcap`. Il Plugin Code ha quattro caratteri con una
sola lettera maiuscola: la prima lettera indica il tipo di progetto, seguita da capitolo ed esempio
(`T05a` è l'Esempio 5a, `E61b` l'Esercizio 6.1, `C10c` l'Esempio 10c). Chi crea i progetti da sé
seguendo il libro può usare i nomi del testo, ricordando di dare a ogni plugin un Plugin Code diverso.

## Come compilare gli esempi dei Capitoli 2 e 3
Ogni esempio è un programma completo: si apre in un progetto *Command Line Tool* (Xcode) o *Console
Application* (Visual Studio), oppure si compila dal terminale:
```
cd Capitolo2
clang++ -std=c++17 Esempio2f.cpp -o Esempio2f && ./Esempio2f
```
Gli esempi formati da più file si compilano insieme:
```
cd Capitolo3/Esempio3i
clang++ -std=c++17 main.cpp FileWav.cpp -o Esempio3i && ./Esempio3i ingresso.wav uscita.wav
```
Su Windows, con Visual Studio, si aggiungono tutti i file `.cpp` allo stesso progetto. Il file
`ingresso.wav` dell'Esempio 3i (2 secondi, stereo, 16 bit) serve per la prova; si può usare qualunque WAV
PCM a 16 bit.

## Come compilare gli esempi del Capitolo 9 (senza JUCE)
```
cd Capitolo9/Esempio9a
g++ -std=c++17 test_DecibelUtils.cpp -o test_db && ./test_db
```
Le istruzioni per ciascun esempio sono nel commento iniziale dei file e in `Capitolo9/README.md`.

## Segnalazioni
Commenti, segnalazioni di errori e suggerimenti: info@diegocapoccitti.it
