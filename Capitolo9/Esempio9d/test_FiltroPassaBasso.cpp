// Capitolo 9 - Esempio 9d
// Verifica numerica del filtro passa-basso di primo ordine dell'Esercizio 5.3.
// Invece di fidarci di una risposta dell'IA ("a 1000 Hz il filtro attenua di 3 dB"),
// misuriamo: generiamo sinusoidi a diverse frequenze, le filtriamo con lo stesso
// algoritmo del plugin e misuriamo l'ampiezza in uscita.
// Confrontiamo due formule per il coefficiente:
//   A) quella dell'Esercizio 5.3:  c = 2*pi*fc / (2*pi*fc + fs)
//   B) una variante proposta dall'IA: c = 1 - exp(-2*pi*fc / fs)
// Compilazione:  g++ -std=c++17 -O2 test_FiltroPassaBasso.cpp -o test_lp && ./test_lp

#include <cmath>
#include <cstdio>
#include <initializer_list>

const double pi = 3.14159265358979323846;

struct FiltroPassaBasso
{
    float coefficient = 0.0f, previousSample = 0.0f;

    void prepara (float cutoffFreq, double sampleRate, bool formulaB)   // come prepareToPlay()
    {
        const float w = 2.0f * (float) pi * cutoffFreq;
        coefficient = formulaB ? 1.0f - std::exp (-w / (float) sampleRate)       // formula B
                               : w / (w + (float) sampleRate);                    // formula A
        previousSample = 0.0f;
    }

    float elabora (float x)          // stesso algoritmo di processBlock() (Capitolo 5)
    {
        float y = coefficient * x + (1.0f - coefficient) * previousSample;
        previousSample = y;
        return y;
    }
};

// Guadagno in dB (a regime) per una sinusoide di ampiezza 1 alla frequenza freq
double guadagnoDb (double freq, double fc, double sr, bool formulaB)
{
    FiltroPassaBasso f;
    f.prepara ((float) fc, sr, formulaB);
    double picco = 0.0;
    const int n = (int) sr;                              // 1 secondo di segnale
    for (int i = 0; i < n; ++i)
    {
        float y = f.elabora ((float) std::sin (2.0 * pi * freq * i / sr));
        if (i > n / 2)                                   // ignora il transitorio iniziale
            picco = std::fmax (picco, std::fabs (y));
    }
    return 20.0 * std::log10 (picco);
}

// Frequenza alla quale il guadagno scende a -3 dB (ricerca a passi di 10 Hz)
double frequenzaMeno3dB (double fc, double sr, bool formulaB)
{
    double f = 10.0;
    while (guadagnoDb (f, fc, sr, formulaB) > -3.0103)
        f += 10.0;
    return f;
}

int main()
{
    const double sr = 44100.0;

    std::printf ("Guadagno con fc = 1000 Hz, fs = 44100 Hz\n%10s %10s %10s\n", "freq (Hz)", "A (dB)", "B (dB)");
    for (double f : { 100.0, 500.0, 1000.0, 2000.0, 5000.0, 10000.0 })
        std::printf ("%10.0f %10.2f %10.2f\n", f, guadagnoDb (f, 1000.0, sr, false), guadagnoDb (f, 1000.0, sr, true));

    std::printf ("\nFrequenza reale a -3 dB\n%12s %12s %12s\n", "fc impostata", "formula A", "formula B");
    for (double fc : { 100.0, 1000.0, 5000.0, 10000.0 })
        std::printf ("%12.0f %12.0f %12.0f\n", fc, frequenzaMeno3dB (fc, sr, false), frequenzaMeno3dB (fc, sr, true));
    return 0;
}
