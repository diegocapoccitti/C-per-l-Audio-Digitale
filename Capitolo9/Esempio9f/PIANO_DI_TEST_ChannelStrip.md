# Capitolo 9 – Piano di test del plugin ChannelStrip (Capitolo 10)

Bozza generata con l'aiuto di un assistente IA e poi rivista e completata a mano
(vedi paragrafo 9.9). Ogni voce va eseguita e il risultato annotato.

| #  | Area        | Procedura | Risultato atteso | Esito |
|----|-------------|-----------|------------------|-------|
| 1  | Bus         | Caricare il plugin su una traccia mono e su una stereo | Il plugin si carica in entrambi i casi, nessun crash | |
| 2  | Bus         | Tentare il caricamento su una traccia 5.1 | Il plugin non è disponibile | |
| 3  | Bypass      | Attivare il bypass con segnale in ingresso | Uscita identica all'ingresso; meter OUT = meter IN | |
| 4  | EQ – HP     | Rumore rosa, freq_hp da 20 Hz a 500 Hz | Attenuazione crescente delle basse frequenze | |
| 5  | EQ – Bell   | Sinusoide a 1 kHz, freq_bell = 1 kHz, gain_bell = 2 | Aumento di circa +6 dB | |
| 6  | EQ – LP     | Rumore rosa, freq_lp da 20 kHz a 2 kHz | Attenuazione delle alte frequenze | |
| 7  | Compressore | Threshold -30 dB, ratio 4, segnale a -10 dB | Riduzione di livello coerente con ratio e threshold | |
| 8  | Output gain | output_gain = -6 dB | Livello in uscita ridotto di 6 dB | |
| 9  | Automazione | Automatizzare freq_hp nella DAW | Il filtro segue l'automazione senza click evidenti | |
| 10 | Stato       | Salvare il progetto, chiuderlo e riaprirlo | Tutti i 13 parametri ripristinati | |
| 11 | Sample rate | Cambiare la frequenza di campionamento a 96 kHz durante la sessione | Filtri ancora corretti (prepareToPlay + updateAllParameters) | |
| 12 | Meter       | Segnale oltre 0 dBFS, poi clic sul meter | Indicatore di clip acceso, poi azzerato dal clic | |
| 13 | Validazione | `pluginval --strictness-level 5 --validate <percorso>/ChannelStrip.vst3` | Tutti i test superati | |

Nota: pluginval è un validatore gratuito e open source (https://github.com/Tracktion/pluginval)
che carica il plugin, ne automatizza i parametri e verifica stabilità e salvataggio dello stato.
