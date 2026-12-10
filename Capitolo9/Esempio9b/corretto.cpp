// Capitolo 9 - Esempio 9b (versione corretta)
// Compilazione:  g++ -std=c++17 -Wall corretto.cpp -o corretto
#include <vector>

using t_sample = float;   // CORREZIONE 3: come con GENLIB_USE_FLOAT32=1 (Capitolo 8)
void perform (t_sample** ins, t_sample** outs, long n) { (void) ins; (void) outs; (void) n; }

class Processore
{
public:
    virtual ~Processore() = default;
    virtual void parametroCambiato (float nuovoValore) = 0;
    float getLivello() const;
private:
    void aggiornaMeter() {}
    float livello = 0.0f;
};

class Gain : public Processore
{
public:
    void parametroCambiato (float nuovoValore) override;   // 'override' solo qui
};

// CORREZIONE 1: nessun 'override' nella definizione
void Gain::parametroCambiato (float nuovoValore)
{
    (void) nuovoValore;
}

// CORREZIONE 2: un "getter" const si limita a leggere lo stato;
// l'aggiornamento del meter va fatto altrove (ad esempio nel timer dell'editor)
float Processore::getLivello() const
{
    return livello;
}

int main()
{
    std::vector<float> sinistro (512), destro (512);
    float* canali[] = { sinistro.data(), destro.data() };
    perform (canali, canali, 512);
    return 0;
}
