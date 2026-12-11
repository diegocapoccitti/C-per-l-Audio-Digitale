// Capitolo 9 - Esempio 9c
// Test di regressione: il codice riorganizzato deve dare ESATTAMENTE gli stessi
// coefficienti del codice originale del Capitolo 10, e la risposta in frequenza
// deve rispettare alcune proprietà note dei filtri.
// Compilazione:  g++ -std=c++17 test_BiquadCoefficients.cpp -o test_biquad && ./test_biquad

#include "BiquadCoefficients.h"
#include <complex>
#include <cstdio>
#include <initializer_list>

static int errori = 0;
static void verifica (const char* nome, double ottenuto, double atteso, double toll)
{
    bool ok = std::fabs (ottenuto - atteso) <= toll;
    std::printf ("%-44s %12.6f  atteso %12.6f  %s\n", nome, ottenuto, atteso, ok ? "OK" : "ERRORE");
    if (! ok) ++errori;
}

// --- Codice ORIGINALE del Capitolo 10 (copiato dal paragrafo 10.5) ---
// Nel Capitolo 10 il guadagno del bell è in dB: il guadagno lineare usato qui
// corrisponde a 10^(dB/20), quindi sqrt(gain) = 10^(dB/40).
static BiquadCoefficients originaleHP (float hpFreq, double sr)
{
    float omega = hpFreq * 6.28318530717958647692f / (float) sr;
    float sn = std::sin (omega), cs = std::cos (omega), q = 1.f;
    float alpha = sn * 0.5 / q;
    float b0 = 1.f / (1.f + alpha);
    BiquadCoefficients c;
    c.a2 = ((1.f + cs) * 0.5f) * b0;  c.a0 = c.a2;  c.a1 = -(1.f + cs) * b0;
    c.b1 = (-2.f * cs) * b0;          c.b2 = (1.f - alpha) * b0;
    return c;
}

// Modulo della risposta in frequenza |H(e^jw)| alla frequenza f
static double modulo (const BiquadCoefficients& c, double f, double sr)
{
    const std::complex<double> z1 = std::polar (1.0, -2.0 * M_PI * f / sr);   // z^-1
    const double a0 = c.a0, a1 = c.a1, a2 = c.a2, b1 = c.b1, b2 = c.b2;
    const auto num = a0 + a1 * z1 + a2 * z1 * z1;
    const auto den = 1.0 + b1 * z1 + b2 * z1 * z1;
    return std::abs (num / den);
}

int main()
{
    const double sr = 48000.0;

    // 1) Regressione: stessi coefficienti del codice originale
    for (float f : { 20.f, 100.f, 1000.f, 5000.f, 15000.f })
    {
        auto nuovo = biquad::passaAlto (f, sr), vecchio = originaleHP (f, sr);
        verifica ("HP: a0 nuovo = a0 originale", nuovo.a0, vecchio.a0, 1e-6);
        verifica ("HP: b2 nuovo = b2 originale", nuovo.b2, vecchio.b2, 1e-6);
    }

    // 2) Proprietà della risposta in frequenza
    auto hp = biquad::passaAlto (1000.f, sr);
    verifica ("HP 1 kHz: guadagno in continua (0 Hz)",   modulo (hp, 0.0, sr),      0.0, 1e-6);
    verifica ("HP 1 kHz: guadagno a Nyquist",            modulo (hp, sr / 2, sr),   1.0, 1e-4);
    verifica ("HP 1 kHz: guadagno a 1 kHz (= Q = 1)",    modulo (hp, 1000.0, sr),   1.0, 1e-3);

    auto lp = biquad::passaBasso (1000.f, sr);
    verifica ("LP 1 kHz: guadagno in continua",          modulo (lp, 0.0, sr),      1.0, 1e-4);
    verifica ("LP 1 kHz: guadagno a Nyquist",            modulo (lp, sr / 2, sr),   0.0, 1e-4);

    auto pk = biquad::bell (2000.f, 2.0f, 1.0f, sr);    // +6 dB circa
    verifica ("Bell 2 kHz, gain 2: guadagno a 2 kHz",    modulo (pk, 2000.0, sr),   2.0, 1e-3);
    verifica ("Bell 2 kHz, gain 2: guadagno in continua",modulo (pk, 0.0, sr),      1.0, 1e-4);

    std::printf ("\n%s (%d errori)\n", errori == 0 ? "TUTTI I TEST SUPERATI" : "TEST FALLITI", errori);
    return errori == 0 ? 0 : 1;
}
