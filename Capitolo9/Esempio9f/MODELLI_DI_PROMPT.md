# Capitolo 9 – Modelli di richiesta (prompt) per l'assistente IA

Copiare il modello, sostituire le parti tra `< >` e incollare sempre il codice
e i messaggi di errore **completi**. Non incollare mai password, chiavi di
licenza o codice che non si ha il diritto di condividere.

## 1. Contesto da indicare sempre
```
Sto sviluppando un plugin audio con JUCE <versione> (C++17), progetto generato
con Projucer, IDE <Xcode/Visual Studio> su <macOS/Windows>.
Il codice gira in processBlock() sul thread audio: niente allocazioni,
niente lock, niente stampe, niente chiamate bloccanti.
```

## 2. Capire un frammento di codice (9.3)
```
<contesto>
Spiegami riga per riga il codice seguente, come a uno studente che conosce
le basi del C++. Per ogni funzione JUCE usata indica il nome esatto della classe
così che io possa verificarla su https://docs.juce.com.
<codice>
```

## 3. Correggere un errore di compilazione (9.4)
```
<contesto>
Il compilatore restituisce questo errore (testo completo):
<errore>
Questo è il codice coinvolto (file e righe):
<codice>
Spiegami prima la CAUSA dell'errore, poi proponi la correzione minima,
senza riscrivere parti di codice che non c'entrano.
```

## 4. Interpretare la documentazione (9.5)
```
<contesto>
Ecco il testo della documentazione ufficiale di <classe/metodo>:
<testo copiato da docs.juce.com>
Spiegamelo con parole semplici e fammi un esempio minimo coerente con
questa versione dell'API. Se non sei sicuro di un dettaglio, dimmelo.
```

## 5. Ottimizzare o riorganizzare (9.6)
```
<contesto>
Riorganizza questo codice applicando il principio DRY, SENZA cambiarne il
comportamento. Elenca le modifiche e proponi un test che dimostri che il
risultato è identico a quello originale.
<codice>
```

## 6. Sviluppare e verificare un algoritmo DSP (9.7)
```
<contesto>
Mi serve <algoritmo> con questi requisiti: <frequenza di campionamento,
range dei parametri, mono/stereo>. Fornisci la formula con la fonte
bibliografica e un programma di test in C++ standard (senza JUCE) che
misuri la risposta e la confronti con i valori teorici.
```

## 7. Revisione critica (9.8)
```
<contesto>
Fai una revisione di questo codice come farebbe uno sviluppatore audio esperto:
sicurezza real-time, thread, gestione dei canali, numeri non validi (NaN,
denormali), API JUCE inesistenti o deprecate. Non riscrivere il codice:
elenca i problemi in ordine di gravità.
<codice>
```

## 8. Documentare (9.9)
```
Scrivi i commenti in stile Doxygen per questa classe, in italiano, senza
modificare il codice. Descrivi cosa fa ogni metodo, i parametri, il thread
da cui può essere chiamato e le eventuali precondizioni.
<codice>
```
