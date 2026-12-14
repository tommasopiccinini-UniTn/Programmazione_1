# Gestione dei file in C — Scheda riassuntiva
**Dispensa:** 8.2 GestioneFile.

## Stream
Uno **stream** è un'astrazione per leggere e scrivere dati, sempre con le stesse funzioni, che dietro ci sia un file su disco, la tastiera o il video. Ogni stream termina con un **EOF**.

| | Flusso di **testo** | Flusso **binario** |
|---|---|---|
| Cos'è | righe di caratteri separate da `'\n'` | sequenza di byte |
| Traduzione | alcuni caratteri possono essere convertiti (es. `'\n'` → CR+LF su Windows) | nessuna: i byte scritti sono esattamente quelli sul disco |
| Modalità | `"r"`, `"w"`, `"a"` | `"rb"`, `"wb"`, `"ab"` |

## La struttura FILE
**`FILE`** è una **struttura** (definita in `<stdio.h>`) che contiene le informazioni per gestire un file aperto, fornite e aggiornate dal sistema operativo:
- **modalità di utilizzo**: lettura, scrittura o lettura e scrittura;
- **posizione corrente**: il prossimo byte da leggere o scrivere;
- **indicatore di errore** (lettura e/o scrittura);
- **indicatore di end-of-file** (EOF).

Il programma non usa mai la struttura direttamente, ma un **puntatore** a essa:
~~~c
FILE *fp;
~~~
Questo puntatore lo restituisce **`fopen`** quando apre il file: il sistema operativo tiene una **tabella dei file aperti** e `fp` punta alla riga di quel file.

All'avvio del programma sono già aperti tre stream standard, anche loro di tipo `FILE*`:
- **`stdin`**: tastiera, usato da `scanf`;
- **`stdout`**: video, usato da `printf`;
- **`stderr`**: video, per i messaggi di errore.

## Aprire e chiudere
~~~c
#include <stdio.h>
#include <stdlib.h>

FILE *fp = fopen("dati.txt", "r");
if (fp == NULL) {                 // apertura fallita
    printf("Errore apertura file\n");
    exit(1);
}
/* ... uso del file ... */
fclose(fp);
~~~
- **`fopen(nome, modalità)`** apre il file (eventualmente creandolo), gli associa uno stream e restituisce il `FILE*`. Restituisce **NULL** se fallisce, per esempio con `"r"` su un file che non esiste: va **sempre** controllato.
- **`fclose(fp)`** chiude lo stream e scrive sul file i dati rimasti nel **buffer** (flushing). Restituisce **0** se va a buon fine.
- Se non chiudi il file rischi di perdere i dati rimasti nel buffer. Alla fine normale del programma i file vengono chiusi da soli, ma **non in caso di crash**.

## Modalità di apertura
| Modalità | Uso | Se il file non esiste | Se esiste | Dove si parte |
|---|---|---|---|---|
| **r** | lettura | errore (NULL) | lo legge | inizio |
| **w** | scrittura | lo crea | lo **svuota** | inizio |
| **a** | scrittura (append) | lo crea | lo mantiene | **fine** |
| **r+** | lettura e scrittura | errore (NULL) | lo mantiene | inizio |
| **w+** | lettura e scrittura | lo crea | lo **svuota** | inizio |
| **a+** | lettura e scrittura | lo crea | lo mantiene | lettura dall'inizio, scrittura sempre in fondo |

Aggiungendo **b** (`"rb"`, `"wb"`, `"ab"`, `"r+b"`, `"w+b"`, `"a+b"`) si hanno le stesse modalità in **binario**.

## Leggere e scrivere
| Cosa | Scrittura → cosa torna | Lettura → cosa torna | Fine file / errore |
|---|---|---|---|
| un carattere | `fputc(c, fp)` → il carattere scritto | `fgetc(fp)` → il carattere letto (come `int`) | restituisce **EOF** |
| una stringa | `fputs(s, fp)` → valore non negativo | `fgets(s, n, fp)` → `s` (la stringa letta) | `fputs` restituisce **EOF**, `fgets` restituisce **NULL** |
| dati formattati | `fprintf(fp, "%d", x)` → n° di caratteri scritti | `fscanf(fp, "%d", &x)` → n° di elementi letti | `fprintf` negativo; `fscanf` meno elementi del previsto (o EOF) |
| blocchi binari | `fwrite(&x, sizeof(x), n, fp)` → n° di elementi scritti | `fread(&x, sizeof(x), n, fp)` → n° di elementi letti | restituiscono meno di n (`fread` 0 a fine file) |

### Caratteri: `fputc` / `fgetc`
~~~c
#include <stdio.h>

int main() {
    // scrive le lettere maiuscole A..Z
    FILE *fp = fopen("lettere.txt", "w");
    if (fp == NULL) return 1;
    for (char c = 'A'; c <= 'Z'; c++)
        fputc(c, fp);
    fclose(fp);

    // le rilegge una alla volta e le stampa
    fp = fopen("lettere.txt", "r");
    if (fp == NULL) return 1;
    int c;                              // int, non char: deve poter contenere EOF
    while ((c = fgetc(fp)) != EOF)
        putchar(c);
    printf("\n");
    fclose(fp);
    return 0;
}
~~~

### Stringhe: `fputs` / `fgets`
~~~c
#include <stdio.h>

int main() {
    FILE *fp = fopen("testo.txt", "w");
    if (fp == NULL) return 1;
    fputs("hello world\n", fp);         // fputs non aggiunge '\n': va scritto
    fputs("seconda riga\n", fp);
    fclose(fp);

    fp = fopen("testo.txt", "r");
    if (fp == NULL) return 1;
    char riga[100];
    while (fgets(riga, 100, fp) != NULL)  // legge al più 99 caratteri, '\n' compreso
        printf("%s", riga);
    fclose(fp);
    return 0;
}
~~~
`fgets` mette nella stringa anche il `'\n'` letto e aggiunge `'\0'` alla fine.

### Dati formattati: `fprintf` / `fscanf`
~~~c
#include <stdio.h>

int main() {
    // scrive nome e voto su ogni riga
    FILE *fp = fopen("voti.txt", "w");
    if (fp == NULL) return 1;
    fprintf(fp, "%s %d\n", "Anna", 28);
    fprintf(fp, "%s %d\n", "Luca", 30);
    fclose(fp);

    // aggiunge una riga in fondo senza cancellare le precedenti
    fp = fopen("voti.txt", "a");
    if (fp == NULL) return 1;
    fprintf(fp, "%s %d\n", "Sara", 25);
    fclose(fp);

    // rilegge tutto e calcola la media
    fp = fopen("voti.txt", "r");
    if (fp == NULL) return 1;
    char nome[20];
    int voto, somma = 0, n = 0;
    while (fscanf(fp, "%s %d", nome, &voto) == 2) {   // 2 = elementi letti
        printf("%s: %d\n", nome, voto);
        somma += voto;
        n++;
    }
    fclose(fp);
    if (n > 0) printf("Media: %.2f\n", (float)somma / n);
    return 0;
}
~~~
`fscanf` legge le stringhe fino a uno spazio, un a capo o un tab. `fprintf` e `fscanf` restituiscono il numero di elementi effettivamente scritti o letti, oppure un valore negativo (o **EOF**) in caso di errore.

### Binario: `fwrite` / `fread`
~~~c
#include <stdio.h>
#include <string.h>

typedef struct {
    char nome[20];
    int eta;
} Persona;

int main() {
    Persona v[3];
    strcpy(v[0].nome, "Anna"); v[0].eta = 20;
    strcpy(v[1].nome, "Luca"); v[1].eta = 22;
    strcpy(v[2].nome, "Sara"); v[2].eta = 19;

    // scrive l'intero array di struct in un colpo
    FILE *fp = fopen("persone.dat", "wb");
    if (fp == NULL) return 1;
    fwrite(v, sizeof(Persona), 3, fp);
    fclose(fp);

    // rilegge una struct alla volta fino alla fine del file
    fp = fopen("persone.dat", "rb");
    if (fp == NULL) return 1;
    Persona p;
    while (fread(&p, sizeof(Persona), 1, fp) == 1)
        printf("%s %d\n", p.nome, p.eta);
    fclose(fp);
    return 0;
}
~~~
`fwrite` e `fread` restituiscono il numero di **elementi** trasferiti, non di byte. Il file binario non è leggibile con un editor di testo.

## EOF e gestione errori
- **`feof(fp)`**: vero se si è raggiunta la fine del file. Vale solo **dopo** una lettura fallita, quindi nei cicli si controlla il valore restituito dalla lettura.
- **`ferror(fp)`**: vero se c'è stato un errore di lettura o scrittura.
- **`clearerr(fp)`**: azzera i due indicatori.

## Accesso casuale e altre operazioni
**`fseek(fp, offset, origine)`** sposta la posizione corrente di `offset` byte a partire da:
- **SEEK_SET**: inizio del file;
- **SEEK_CUR**: posizione corrente;
- **SEEK_END**: fine del file.

**`rewind(fp)`** torna all'inizio del file, come `fseek(fp, 0, SEEK_SET)`.

~~~c
// legge la terza Persona del file, senza leggere le prime due
FILE *fp = fopen("persone.dat", "rb");
Persona p;
fseek(fp, 2 * sizeof(Persona), SEEK_SET);
fread(&p, sizeof(Persona), 1, fp);
fclose(fp);
~~~

Operazioni sui file interi (restituiscono **0** se riescono):
~~~c
if (rename("dati.txt", "newdati.txt") == 0) printf("file rinominato correttamente\n");
else printf("errore rinominazione file\n");

if (remove("newdati.txt") == 0) printf("file cancellato correttamente\n");
else printf("errore cancellazione file\n");
~~~

## Errori tipici
- Aprire con **w** pensando di conservare il contenuto precedente: serve **a**.
- Usare **fp** senza controllare **NULL**.
- Scrivere un ciclo **while (!feof(fp))** e poi elaborare dati non letti: meglio controllare il risultato della lettura.
- Conservare il risultato di **fgetc** in **char**, perdendo la distinzione affidabile con **EOF**.
- Dimenticare **fclose**, perdendo i dati rimasti nel buffer.
- Aprire in testo un file scritto in binario (o viceversa).
