// Capitolo 9 - Esempio 9a
// Funzioni di conversione tra decibel e guadagno lineare (magnitudo).
// Codice ottenuto con l'aiuto di un assistente IA e poi verificato
// con il programma di test test_DecibelUtils.cpp.

#pragma once
#include <cmath>

namespace dbutils
{
    // Soglia sotto la quale consideriamo il segnale "silenzio"
    constexpr float minusInfinityDb = -100.0f;

    // Converte un valore in dB in un guadagno lineare: g = 10^(dB/20)
    inline float decibelsToGain (float decibels)
    {
        if (decibels <= minusInfinityDb)
            return 0.0f;                               // silenzio
        return std::pow (10.0f, decibels / 20.0f);
    }

    // Converte un guadagno lineare in dB: dB = 20 * log10(g)
    inline float gainToDecibels (float gain)
    {
        if (gain <= 0.0f)
            return minusInfinityDb;                    // evita log10(0) = -infinito
        float db = 20.0f * std::log10 (gain);
        return db < minusInfinityDb ? minusInfinityDb : db;
    }
}
