// Capitolo 9 - Esempio 9a
// Programma di test: verifica le funzioni generate dall'IA su valori noti.
// Compilazione:  g++ -std=c++17 test_DecibelUtils.cpp -o test_db  &&  ./test_db

#include "DecibelUtils.h"
#include <cstdio>
#include <cmath>

static int errori = 0;

static void verifica (const char* descrizione, float ottenuto, float atteso, float tolleranza)
{
    bool ok = std::fabs (ottenuto - atteso) <= tolleranza;
    std::printf ("%-36s ottenuto %10.5f  atteso %10.5f  %s\n",
                 descrizione, ottenuto, atteso, ok ? "OK" : "ERRORE");
    if (! ok) ++errori;
}

int main()
{
    using namespace dbutils;

    verifica ("0 dB -> guadagno 1",          decibelsToGain (0.0f),   1.0f,     1e-6f);
    verifica ("-6 dB -> circa 0.501",         decibelsToGain (-6.0f),  0.50119f, 1e-4f);
    verifica ("+12 dB -> circa 3.981",        decibelsToGain (12.0f),  3.98107f, 1e-4f);
    verifica ("-100 dB -> silenzio",          decibelsToGain (-100.f), 0.0f,     0.0f);
    verifica ("guadagno 0.5 -> circa -6.02 dB", gainToDecibels (0.5f), -6.0206f, 1e-3f);
    verifica ("guadagno 0 -> -100 dB",        gainToDecibels (0.0f),   -100.0f,  0.0f);

    // Andata e ritorno: dB -> guadagno -> dB deve restituire il valore iniziale
    for (float db = -60.0f; db <= 12.0f; db += 6.0f)
        verifica ("andata e ritorno", gainToDecibels (decibelsToGain (db)), db, 1e-3f);

    std::printf ("\n%s (%d errori)\n", errori == 0 ? "TUTTI I TEST SUPERATI" : "TEST FALLITI", errori);
    return errori == 0 ? 0 : 1;
}
