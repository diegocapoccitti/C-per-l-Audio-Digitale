#pragma once
#include <cmath>
#include <vector>

// Un blocco di campioni: un puntatore per ogni canale, come l'AudioBuffer di JUCE
struct Blocco {
    std::vector<float*> canali;
    int numCampioni = 0;
};

// Classe base astratta: ogni effetto viene preparato una volta e poi elabora un blocco alla volta,
// come prepareToPlay() e processBlock() di un plugin
class Effetto {
public:
    virtual ~Effetto() = default;
    virtual void prepara(double sampleRate, int campioniTotali) = 0;
    virtual void elabora(Blocco& blocco) = 0;
};

// Guadagno costante, espresso in dB
class Guadagno : public Effetto {
public:
    Guadagno(float guadagnoDb) : guadagno(std::pow(10.0f, guadagnoDb / 20.0f)) {}

    void prepara(double, int) override {}

    void elabora(Blocco& blocco) override {
        for (float* canale : blocco.canali)
            for (int i = 0; i < blocco.numCampioni; ++i)
                canale[i] *= guadagno;
    }

private:
    float guadagno;
};

// Dissolvenza lineare all'inizio (fade in) e alla fine (fade out) del file
class Fade : public Effetto {
public:
    Fade(double secondiIn, double secondiOut) : durataIn(secondiIn), durataOut(secondiOut) {}

    void prepara(double sampleRate, int campioniTotali) override {
        campioniIn = static_cast<int>(durataIn * sampleRate);
        campioniOut = static_cast<int>(durataOut * sampleRate);
        totale = campioniTotali;
        posizione = 0;
    }

    void elabora(Blocco& blocco) override {
        for (int i = 0; i < blocco.numCampioni; ++i) {
            float livello = guadagnoAlCampione(posizione + i);
            for (float* canale : blocco.canali)
                canale[i] *= livello;
        }
        posizione += blocco.numCampioni;            // il fade ricorda dove è arrivato
    }

private:
    float guadagnoAlCampione(int n) const {
        if (n < campioniIn)
            return static_cast<float>(n) / campioniIn;
        if (n >= totale - campioniOut)
            return static_cast<float>(totale - n) / campioniOut;
        return 1.0f;
    }

    double durataIn, durataOut;
    int campioniIn = 0, campioniOut = 0, totale = 0, posizione = 0;
};
