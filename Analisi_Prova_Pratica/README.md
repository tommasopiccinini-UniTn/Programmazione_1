# Analisi della Prova al Calcolatore – PROG1

Fonti analizzate: 32 prove al calcolatore (13 dal 2015 al 2017 e 19 dal 2023 al 2026), dagli zip `Esercitazioni/TestiEsame_*.zip` e dai PDF `Esercitazioni/*ProvaCalcolatore*.pdf`.
Le prove dal 2023 al 2026 hanno **sempre lo stesso schema**. Questa analisi si basa soprattutto su quelle.

## Formato
- 70 minuti, 21 punti, sufficienza a 10.
- Si consegna un progetto con 3 file: `dati.h`, `dati.cpp` e `main.cpp`.
- È valutata la leggibilità del codice. **Il codice commentato non viene corretto.**
- Nessun appunto e nessun internet: tutto va saputo scrivere a memoria.

## Lo schema fisso (19 prove su 19, dal 2023 al 2026)

Ogni prova è lo stesso esercizio con nomi diversi (piste da sci, ticket, treni, mele…):

| Punto | Cosa chiede | Punti tipici |
|---|---|---|
| **A** | Tipi in `dati.h` e implementazione in `dati.cpp`: un `enum`, una `struct` dato (con `char nome[20]`, un `int`, un `float` e l'enum) con costruttori, distruttore e `stampa()`, più la **struttura contenitore** | 3–9 |
| **B** | `main.cpp`: `#include "dati.h"`, ciclo che crea N elementi e li inserisce, poi stampa, salvataggio e deallocazione | 1–7 |
| **C** | Funzione `crea…(T* x)` che riempie la struct: enum **casuale**, numero **da tastiera con controllo dell'input**, `float` **casuale in un intervallo**, nome **da tastiera** | 3–4 |
| **D** | `add…`: inserisce nella struttura (put, push, insertFirst, insertLast o inserimento ordinato) | 1–5 |
| **E** | `stampa…`: stampa tutto in un formato preciso, **con l'enum stampato come etichetta** (`"AUTO"`, non `0`) | 2–4 |
| **F** | `save…` o `estrai…`: **svuota** la struttura (get, pop o removeFirst) e scrive su **file `.txt`** solo gli elementi che rispettano una condizione | 3–6 |

## Cosa c'è SICURAMENTE (19 prove su 19)
1. Divisione in **`dati.h` / `dati.cpp` / `main.cpp`**, con include guard (`#ifndef … #define … #endif`).
2. `typedef enum` e una **funzione o `switch` che converte l'enum in stringa**, a video e su file.
3. `struct` con **costruttore a 0 parametri**, spesso anche **costruttore con tutti i parametri**, **distruttore** `~T()` e metodo `stampa()`. I metodi si dichiarano nel `.h` e si implementano nel `.cpp` con `T::metodo()`.
4. **`char nome[20]`**: lettura con `cin >> nome` e copia con `strcpy(dest, src)` (`#include <cstring>`).
5. **Numeri casuali**: `srand(time(NULL))` una sola volta nel `main`; intero tra min e max; `float` tra min e max; enum casuale.
6. **Controllo dell'input**: ciclo `while` che richiede il valore finché non è nell'intervallo.
7. **Passaggio per indirizzo**: `crea(&p)` con `void crea(T* p)`, accesso ai campi con `p->campo`.
8. **Scrittura su file**: `fopen` / `fprintf` / `fclose` (oppure `ofstream`), controllando che il puntatore non sia `NULL`.
9. **Ciclo di svuotamento** con estrazione e condizione (`if campo == VALORE`) → scrittura su file.
10. **`new` / `delete`** per nodi, array dinamici e strutture create nell'heap.

## La struttura contenitore: una di queste quattro

| Struttura | Prove (2023–2026) | Quando |
|---|---|---|
| **Liste semplici con `Tnodo`** (anche un array di liste `Tnodo* v[DIM]`, oppure LIFO con lista) | **8/19** | 080223, 110124, 260824, 170125, 090625, 030925, 140126, 110626 |
| **Coda FIFO circolare con array** (`n, dim, head, tail, *s`) | **5/19** | 130123, 060923, 140224, 160725, 190226 |
| **Stack LIFO con array** (`dim, n, *s`), anche due stack in una struct | **4/19** | 190623, 240624, 100225, 070726 |
| **Lista doppiamente concatenata** (`prev`, `next`) | **2/19** | 310723, 080926 |

Le operazioni da saper scrivere a memoria, senza errori:
- **Lista semplice:** `insertFirst`, `insertLast`, `removeFirst`, `insertOrder` (inserimento ordinato, gestendo la lista vuota), stampa con un ciclo `while (p != NULL)`. Le funzioni restituiscono il nuovo `Tnodo*` (testa aggiornata).
- **LIFO con lista:** `push` (= insertFirst), `read` (legge la testa), `pop` (rimuove la testa con `delete`).
- **FIFO circolare con array:** costruttore `TcodaFIFO(int _dim)` con `s = new T[dim]`, `isEmpty`, `isFull`, `put` (scrive in `tail`, poi `tail = (tail+1) % dim`), `get` (legge da `head`, poi `head = (head+1) % dim`), distruttore con `delete[] s`.
- **Stack con array:** `push` (`s[n++]`), `pop` (`s[--n]`), `isEmpty` (`n == 0`), `isFull` (`n == dim`), distruttore con `delete[] s`.
- **Lista doppia:** `insertFirst` aggiornando anche `prev` del vecchio primo nodo; `removeFirst` mettendo a `NULL` il `prev` della nuova testa.
- **Array di strutture nell'heap:** `TcodaFIFO* v[3]` → `v[i] = new TcodaFIFO(5)` e alla fine `delete v[i]`; `TipoStack* v = new TipoStack[3]` → alla fine `delete[] v`.

## Le parti "colla" che servono in ogni prova
Codice verificato con `g++ -Wall`. Sono pezzi generici, non soluzioni d'esame.

```cpp
// dati.h
#ifndef DATI_H
#define DATI_H
#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <cstring>
using namespace std;
// ... typedef enum, struct, prototipi delle funzioni
#endif
```

```cpp
// enum -> etichetta (si usa sia in stampa() sia per il file)
const char* nomeMezzo(Tmezzo m) {
  switch (m) {
    case AUTO: return "AUTO";
    case MOTO: return "MOTO";
    case TRATTORE: return "TRATTORE";
    default: return "N/A";
  }
}

// casuali (srand(time(NULL)); una volta sola nel main, #include <ctime>)
int casuale(int min, int max) { return rand() % (max - min + 1) + min; }
float casualeF(float min, float max) { return min + (float)rand() / RAND_MAX * (max - min); }
Tmezzo t = (Tmezzo)(rand() % 3);   // enum casuale

// input con controllo
cin >> cil;
while (cil < 600 || cil > 4000) { cout << "Errore, ripeti: "; cin >> cil; }

// file
FILE* fp = fopen("out.txt", "w");   // "a" per aggiungere in fondo
if (fp == NULL) { cout << "Errore apertura file"; return; }
fprintf(fp, "%s targa=%s cilindrata=%d (%.2f)\n", nomeMezzo(t), targa, cil, kw);
fclose(fp);
```

Attenzione: se `save…` scrive su file **un elemento per volta** (es. 190623, 240624, 100225), apri il file in modalità `"a"`. Con `"w"`, ogni chiamata cancella quello che c'era prima.

## Trappole viste nei testi
- **Ritorno della testa:** `push`, `pop`, `add…` e `salva…` devono restituire il `Tnodo*` aggiornato, e nel `main` bisogna riassegnarlo (`lista = addX(lista, x);`). Il testo lo ricorda spesso: "Attenzione al parametro di ritorno!".
- **Inizializzare a `NULL`** ogni elemento di `Tnodo* v[DIM]` prima dell'uso.
- **Coda piena o stack pieno:** non fare nulla, oppure stampare un errore, oppure salvare su file, secondo il testo.
- **Indice scelto dall'enum** (`x = 0` se AUTO, `x = 1` se MOTO…): si fa con uno `switch`.
- **Contatore progressivo** passato come `id` (190226, 070726, 190623).
- **Calcoli extra nella funzione F:** somma dei km, percentuale di elementi con una certa proprietà (140126, 110626).
- **`bool` stampato come testo** ("OK" / "NON OK").
- **`const`** sul metodo `stampa() const` (prove del 2026).
- **Deallocazione:** ogni `removeFirst` o `pop` deve fare `delete` del nodo rimosso.

## Soluzioni di riferimento nel repository
Gli zip delle prove dal 2023 in poi (`TestiEsame_aa2023-24.zip`, `TestiEsame_aa2024-25.zip`) contengono, oltre al PDF del testo, un `.zip` con un progetto Dev-C++ **risolto** (`dati.h`, `dati.cpp`, `main.cpp`). Usali **solo per correggere** dopo aver provato da solo. Nota: nella soluzione del 03/09/2025 `estraiQtaExtra` scorre la lista senza fare `delete` dei nodi; all'esame fallo.

## Piano di allenamento (fai un tipo alla volta, a tempo)
1. **Colla**: scrivi da zero `dati.h` / `dati.cpp` / `main.cpp` con un enum, una struct e la funzione `crea…`, finché compila al primo colpo (≈20 minuti).
2. **Liste semplici** (8/19, la più frequente): `03/09/2025` (array di liste con insertFirst), poi `14/01/2026` (insertLast con percentuali), poi `26/08/2024` (insertOrder).
3. **LIFO con lista**: `17/01/2025` e `11/06/2026` (push, read, pop).
4. **FIFO circolare con array**: `14/02/2024`, poi `19/02/2026`.
5. **Stack con array**: `24/06/2024`, poi `10/02/2025` (due stack in una struct, con distruttore).
6. **Lista doppia**: `08/09/2026`.
7. **Simulazione**: una prova intera in **70 minuti**, senza appunti, poi correzione con la soluzione di riferimento.

Obiettivo: la parte A (tipi), la C (crea), la E (stampa) e la F (file) valgono da sole più di 10 punti e sono **sempre le stesse**. Saperle scrivere a memoria basta per la sufficienza.
