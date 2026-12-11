#pragma once
#include <string>
#include <vector>

// Un file audio in memoria: frequenza di campionamento e un vettore di campioni per canale
struct AudioFile {
    double sampleRate = 44100.0;
    std::vector<std::vector<float>> canali;

    int numCanali() const { return static_cast<int>(canali.size()); }
    int numCampioni() const { return canali.empty() ? 0 : static_cast<int>(canali[0].size()); }
};

// Legge un file WAV PCM a 16 bit (mono, stereo o multicanale); restituisce false in caso di errore
bool leggiWav(const std::string& percorso, AudioFile& audio);

// Scrive un file WAV PCM a 16 bit; restituisce false in caso di errore
bool scriviWav(const std::string& percorso, const AudioFile& audio);
