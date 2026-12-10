# Capitolo 9 – Checklist per la revisione del codice proposto dall'IA

Da usare PRIMA di inserire nel progetto codice generato da un assistente IA.

## Compila davvero?
- [ ] Compila senza errori e senza nuovi warning (Xcode / Visual Studio).
- [ ] Ogni classe e metodo JUCE usato esiste nella versione installata (controllo su https://docs.juce.com).
- [ ] Nessuna API deprecata (i warning di deprecazione vanno letti, non ignorati).

## È sicuro per il tempo reale? (processBlock e funzioni chiamate da esso)
- [ ] Nessuna allocazione di memoria (`new`, `std::vector` creati o ridimensionati, `std::string`, `juce::String`).
- [ ] Nessun lock (`std::mutex`, `juce::CriticalSection`) condiviso con la GUI.
- [ ] Nessuna stampa o log (`std::cout`, `DBG`, scrittura su file).
- [ ] Nessun calcolo costante ripetuto per ogni campione (va fatto in `prepareToPlay()` o quando cambia un parametro).

## È corretto?
- [ ] Il numero di canali è letto dal buffer (`getNumChannels()`), non dato per scontato.
- [ ] Le formule sono quelle giuste (es. guadagno = 10^(dB/20), non 10^(dB/10)) e hanno una fonte.
- [ ] Lo stato dei filtri/delay viene azzerato in `prepareToPlay()`.
- [ ] I valori condivisi tra thread usano `std::atomic` o un meccanismo equivalente.
- [ ] Esiste un test (anche minimo) che misura il comportamento del codice.

## Lo capisco?
- [ ] So spiegare ogni riga a un compagno di corso.
- [ ] I commenti descrivono il perché delle scelte, non solo il cosa.
