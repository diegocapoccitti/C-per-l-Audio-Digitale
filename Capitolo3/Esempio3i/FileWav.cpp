#include "FileWav.h"
#include <cstdint>
#include <fstream>

// Il formato WAV memorizza i numeri in little endian: il byte meno significativo viene per primo.
// Leggendo e scrivendo i byte uno alla volta il programma funziona su qualunque processore.

static std::uint32_t leggi32(std::ifstream& file) {
    unsigned char b[4] = {};
    file.read(reinterpret_cast<char*>(b), 4);
    return b[0] | (b[1] << 8) | (b[2] << 16) | (static_cast<std::uint32_t>(b[3]) << 24);
}

static std::uint16_t leggi16(std::ifstream& file) {
    unsigned char b[2] = {};
    file.read(reinterpret_cast<char*>(b), 2);
    return static_cast<std::uint16_t>(b[0] | (b[1] << 8));
}

static void scrivi32(std::ofstream& file, std::uint32_t valore) {
    for (int i = 0; i < 4; ++i)
        file.put(static_cast<char>((valore >> (8 * i)) & 0xFF));
}

static void scrivi16(std::ofstream& file, std::uint16_t valore) {
    file.put(static_cast<char>(valore & 0xFF));
    file.put(static_cast<char>((valore >> 8) & 0xFF));
}

bool leggiWav(const std::string& percorso, AudioFile& audio) {
    std::ifstream file(percorso, std::ios::binary);
    if (!file)
        return false;

    char id[4];
    file.read(id, 4);
    leggi32(file);                                   // dimensione del file, non serve
    char formato[4];
    file.read(formato, 4);
    if (std::string(id, 4) != "RIFF" || std::string(formato, 4) != "WAVE")
        return false;

    int numCanali = 0;
    int bit = 0;
    // Il file è diviso in blocchi ("chunk"): ci servono "fmt " (il formato) e "data" (i campioni)
    while (file.read(id, 4)) {
        std::uint32_t dimensione = leggi32(file);
        std::string nome(id, 4);
        if (nome == "fmt ") {
            std::uint16_t tipo = leggi16(file);      // 1 = PCM
            numCanali = leggi16(file);
            audio.sampleRate = leggi32(file);
            leggi32(file);                           // byte al secondo
            leggi16(file);                           // byte per fotogramma
            bit = leggi16(file);
            if (tipo != 1 || bit != 16 || numCanali < 1)
                return false;                        // gestiamo solo il PCM a 16 bit
            file.seekg(dimensione - 16, std::ios::cur);
        } else if (nome == "data") {
            if (numCanali == 0)
                return false;
            int numCampioni = static_cast<int>(dimensione / (2 * numCanali));
            audio.canali.assign(numCanali, std::vector<float>(numCampioni));
            // I campioni dei canali sono alternati: L R L R ... (interleaved)
            for (int i = 0; i < numCampioni; ++i)
                for (int c = 0; c < numCanali; ++c)
                    audio.canali[c][i] = static_cast<std::int16_t>(leggi16(file)) / 32768.0f;
            return static_cast<bool>(file);
        } else {
            file.seekg(dimensione, std::ios::cur);   // un blocco che non ci interessa
        }
        if (dimensione % 2 == 1)
            file.seekg(1, std::ios::cur);            // i blocchi di lunghezza dispari hanno un byte in più
    }
    return false;
}

bool scriviWav(const std::string& percorso, const AudioFile& audio) {
    std::ofstream file(percorso, std::ios::binary);
    if (!file)
        return false;

    std::uint32_t numCanali = audio.numCanali();
    std::uint32_t byteDati = audio.numCampioni() * numCanali * 2;
    std::uint32_t sampleRate = static_cast<std::uint32_t>(audio.sampleRate);

    file.write("RIFF", 4);
    scrivi32(file, 36 + byteDati);
    file.write("WAVE", 4);
    file.write("fmt ", 4);
    scrivi32(file, 16);                              // dimensione del blocco "fmt "
    scrivi16(file, 1);                               // PCM
    scrivi16(file, static_cast<std::uint16_t>(numCanali));
    scrivi32(file, sampleRate);
    scrivi32(file, sampleRate * numCanali * 2);      // byte al secondo
    scrivi16(file, static_cast<std::uint16_t>(numCanali * 2));
    scrivi16(file, 16);                              // bit per campione
    file.write("data", 4);
    scrivi32(file, byteDati);

    for (int i = 0; i < audio.numCampioni(); ++i) {
        for (std::uint32_t c = 0; c < numCanali; ++c) {
            float campione = audio.canali[c][i];
            if (campione > 1.0f) campione = 1.0f;    // i valori oltre il fondo scala si tagliano
            if (campione < -1.0f) campione = -1.0f;
            scrivi16(file, static_cast<std::uint16_t>(static_cast<std::int16_t>(campione * 32767.0f)));
        }
    }
    return static_cast<bool>(file);
}
