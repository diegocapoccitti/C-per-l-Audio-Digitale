#include <algorithm>
#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include "Effetti.h"
#include "FileWav.h"

int main(int argc, char* argv[]) {
    // I nomi dei file si possono passare dalla riga di comando: Esempio3i ingresso.wav uscita.wav
    std::string ingresso = argc > 1 ? argv[1] : "ingresso.wav";
    std::string uscita = argc > 2 ? argv[2] : "uscita.wav";

    AudioFile audio;
    if (!leggiWav(ingresso, audio)) {
        std::cout << "Impossibile leggere " << ingresso << " (serve un WAV PCM a 16 bit)." << std::endl;
        return 1;
    }
    std::cout << "Letto " << ingresso << ": " << audio.numCanali() << " canali, "
              << audio.numCampioni() << " campioni a " << audio.sampleRate << " Hz." << std::endl;

    // La catena di effetti: un vettore di puntatori alla classe base
    std::vector<std::unique_ptr<Effetto>> catena;
    catena.push_back(std::make_unique<Guadagno>(-6.0f));
    catena.push_back(std::make_unique<Fade>(0.5, 1.0));

    for (auto& effetto : catena)
        effetto->prepara(audio.sampleRate, audio.numCampioni());

    // Elaborazione a blocchi di 512 campioni, come in un plugin
    const int dimensioneBlocco = 512;
    Blocco blocco;
    blocco.canali.resize(audio.numCanali());
    for (int inizio = 0; inizio < audio.numCampioni(); inizio += dimensioneBlocco) {
        blocco.numCampioni = std::min(dimensioneBlocco, audio.numCampioni() - inizio);
        for (int c = 0; c < audio.numCanali(); ++c)
            blocco.canali[c] = audio.canali[c].data() + inizio;
        for (auto& effetto : catena)
            effetto->elabora(blocco);
    }

    if (!scriviWav(uscita, audio)) {
        std::cout << "Impossibile scrivere " << uscita << "." << std::endl;
        return 1;
    }
    std::cout << "Scritto " << uscita << "." << std::endl;
    return 0;
}
