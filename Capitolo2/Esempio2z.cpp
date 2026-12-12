#include <iostream>

int main() {
    // Costanti note già durante la compilazione
    constexpr double frequenzaRiferimento = 48000.0;
    constexpr int numeroPassi = 16;

    // Operatori aritmetici e modulo: dopo l'ultimo passo del sequencer si torna al primo
    int passo = 15;
    passo = (passo + 1) % numeroPassi;
    std::cout << "Passo successivo: " << passo << std::endl;

    // Operatore composto: un accumulatore che somma tre campioni
    float somma = 0.0f;
    somma += 0.5f;
    somma += 0.25f;
    somma += 0.75f;
    std::cout << "Media dei campioni: " << somma / 3 << std::endl;

    // Confronto e operatori logici: un gate aperto se il livello supera la soglia e il bypass è spento
    float livello = 0.3f;
    float soglia = 0.1f;
    bool bypass = false;
    bool aperto = (livello > soglia) && !bypass;
    std::cout << "Gate aperto: " << aperto << std::endl; // stampa 1 (vero)

    // const: un valore calcolato durante l'esecuzione che poi non cambia più
    int bpm = 120;
    const double durataQuarto = 60000.0 / bpm;
    std::cout << "A " << bpm << " BPM un quarto dura " << durataQuarto << " ms" << std::endl;

    // Durata in millisecondi di un buffer di 512 campioni alla frequenza di riferimento
    std::cout << "Un buffer di 512 campioni dura " << 512 / frequenzaRiferimento * 1000.0 << " ms" << std::endl;
    return 0;
}
