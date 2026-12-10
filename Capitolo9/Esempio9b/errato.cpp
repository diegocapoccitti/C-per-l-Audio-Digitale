// Capitolo 9 - Esempio 9b (versione CON ERRORI, non compila)
// Tre errori tipici, simili a quelli incontrati nei capitoli 6 e 8.
// Compilazione:  g++ -std=c++17 errato.cpp
#include <vector>

// Simula una libreria esterna che lavora in double (come il codice gen~ del Capitolo 8)
using t_sample = double;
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
    void parametroCambiato (float nuovoValore) override;
};

// ERRORE 1: 'override' non va ripetuto nella definizione esterna alla classe
void Gain::parametroCambiato (float nuovoValore) override
{
    (void) nuovoValore;
}

// ERRORE 2: un metodo const non può chiamare un metodo non const
float Processore::getLivello() const
{
    aggiornaMeter();
    return livello;
}

int main()
{
    std::vector<float> sinistro (512), destro (512);
    float* canali[] = { sinistro.data(), destro.data() };

    // ERRORE 3: la funzione si aspetta campioni double, noi passiamo float
    perform (canali, canali, 512);
    return 0;
}
