// Capitolo 9 - Esempio 9c
// Refactoring del calcolo dei coefficienti dei filtri del Capitolo 10 (principio DRY).
// Le formule sono le stesse del paragrafo 10.1 (W. Pirkle): sono state solo
// raccolte in funzioni riutilizzabili, separate dalla logica dei parametri.
//
// Convenzione del codice gen~ "biquadStereo":
//   y[n] = a0*x[n] + a1*x[n-1] + a2*x[n-2] - b1*y[n-1] - b2*y[n-2]

#pragma once
#include <cmath>

struct BiquadCoefficients
{
    float a0 = 1.0f, a1 = 0.0f, a2 = 0.0f;   // numeratore
    float b1 = 0.0f, b2 = 0.0f;              // denominatore (b0 normalizzato a 1)
};

namespace biquad
{
    constexpr float twoPi = 6.28318530717958647692f;

    // Grandezze comuni a tutti i filtri: omega, seno, coseno e alpha
    struct Intermedi { float cs, alpha; };

    inline Intermedi calcolaIntermedi (float freq, float q, double sampleRate)
    {
        const float omega = freq * twoPi / (float) sampleRate;
        return { std::cos (omega), std::sin (omega) * 0.5f / q };
    }

    // Filtro passa-alto (Q fisso a 1, come nel Capitolo 10)
    inline BiquadCoefficients passaAlto (float freq, double sampleRate, float q = 1.0f)
    {
        const auto [cs, alpha] = calcolaIntermedi (freq, q, sampleRate);
        const float norm = 1.0f / (1.0f + alpha);
        BiquadCoefficients c;
        c.a0 = (1.0f + cs) * 0.5f * norm;
        c.a1 = -(1.0f + cs) * norm;
        c.a2 = c.a0;
        c.b1 = -2.0f * cs * norm;
        c.b2 = (1.0f - alpha) * norm;
        return c;
    }

    // Filtro passa-basso (Q fisso a 1, come nel Capitolo 10)
    inline BiquadCoefficients passaBasso (float freq, double sampleRate, float q = 1.0f)
    {
        const auto [cs, alpha] = calcolaIntermedi (freq, q, sampleRate);
        const float norm = 1.0f / (1.0f + alpha);
        BiquadCoefficients c;
        c.a0 = (1.0f - cs) * 0.5f * norm;
        c.a1 = (1.0f - cs) * norm;
        c.a2 = c.a0;
        c.b1 = -2.0f * cs * norm;
        c.b2 = (1.0f - alpha) * norm;
        return c;
    }

    // Filtro bell (peaking): guadagno lineare (il parametro "gain_bell" del Capitolo 10 è in dB)
    inline BiquadCoefficients bell (float freq, float guadagnoLineare, float q, double sampleRate)
    {
        const auto [cs, alpha] = calcolaIntermedi (freq, q, sampleRate);
        const float A = std::sqrt (guadagnoLineare);
        const float norm = 1.0f / (1.0f + alpha / A);
        BiquadCoefficients c;
        c.a0 = (1.0f + alpha * A) * norm;
        c.a1 = -2.0f * cs * norm;
        c.a2 = (1.0f - alpha * A) * norm;
        c.b1 = c.a1;
        c.b2 = (1.0f - alpha / A) * norm;
        return c;
    }
}

/*  Uso nel Capitolo 10 (esempio): le funzioni che aggiornano i filtri, chiamate
    nel thread audio all'inizio di processBlock(), si riducono a due righe.

    void ChannelStripAudioProcessor::updateHighPass()
    {
        const auto c = biquad::passaAlto (*parameters.getRawParameterValue ("freq_hp"), getSampleRate());
        hpObj.setCoefficients (c.a0, c.a1, c.a2, c.b1, c.b2);
    }

    Per il bell il parametro "gain_bell" è in dB: va convertito in guadagno lineare
    con juce::Decibels::decibelsToGain() prima di chiamare biquad::bell().
*/
