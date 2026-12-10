# <Nome del plugin>

Breve descrizione (una o due frasi): che cosa fa il plugin e a chi è rivolto.

## Formati e requisiti
- Formati: VST3, AU (macOS), Standalone
- Sistemi: macOS <versione>, Windows <versione>
- Costruito con JUCE <versione>

## Parametri
| ID | Nome | Range | Default | Unità |
|----|------|-------|---------|-------|
| `freq_hp` | HP freq | 20 – 20000 | 20 | Hz |
| ... | | | | |

## Compilazione
1. Aprire `<Nome>.jucer` con Projucer.
2. Verificare i percorsi dei moduli JUCE.
3. Salvare e aprire nell'IDE, compilare in configurazione Release.

## Test
Vedere `PIANO_DI_TEST.md`.

## Uso dell'intelligenza artificiale
Indicare quali parti sono state sviluppate o documentate con l'aiuto di un
assistente IA e come sono state verificate.

## Licenza
<licenza del progetto e licenza JUCE utilizzata (AGPLv3 o licenza JUCE)>
