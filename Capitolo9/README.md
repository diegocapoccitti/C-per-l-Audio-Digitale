# Capitolo 9. Programmare con l'intelligenza artificiale

| Cartella | Paragrafo | Contenuto | Come si usa |
|---|---|---|---|
| `Esempio9a/` | 9.3 | `DecibelUtils.h` (conversioni dB/guadagno) e relativo test | `g++ -std=c++17 test_DecibelUtils.cpp -o test_db && ./test_db` |
| `Esempio9b/` | 9.4 | `errato.cpp` (3 errori di compilazione), `corretto.cpp`, messaggi di errore di clang e g++ | `clang++ -std=c++17 errato.cpp` per vedere gli errori |
| `Esempio9c/` | 9.6 | `BiquadCoefficients.h` (refactoring dei filtri del Capitolo 10) e test di regressione | `g++ -std=c++17 test_BiquadCoefficients.cpp -o test_biquad && ./test_biquad` |
| `Esempio9d/` | 9.7 | Verifica numerica del passa-basso dell'Esercizio 5.3 | `g++ -std=c++17 -O2 test_FiltroPassaBasso.cpp -o test_lp && ./test_lp` |
| `Esempio9e/` | 9.8 | `processBlock` proposto dall'IA con 7 errori e versione corretta | Stessa soluzione dell'Esempio 6b (paragrafo 6.4), con il livello per il meter dell'Esempio 7g |
| `Esempio9f/` | 9.2, 9.8, 9.9 | Modelli di prompt, checklist di revisione, piano di test del ChannelStrip, modello di README | Documenti Markdown |

Gli esempi 9a–9d sono stati compilati ed eseguiti con g++ 13 e clang; il codice JUCE dell'Esempio 9e
è stato verificato sintatticamente con gli header di JUCE (la versione "proposta dall'IA" contiene
volutamente un'API inesistente, `AudioBuffer::normalise()`, e non compila).
