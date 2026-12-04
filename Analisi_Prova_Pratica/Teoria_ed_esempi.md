# Teoria ed esempi – Prova al Calcolatore PROG1

Questa guida copre solo ciò che compare **quasi sicuramente** nella prova (vedi `README.md` di questa cartella).
Tutto il codice proviene da un unico progetto d'esempio (`dati.h`, `dati.cpp`, `main.cpp`, sul tema "libri"). È stato compilato con `g++ -Wall -Wextra`, eseguito e controllato con valgrind: nessun errore e nessuna perdita di memoria.

Il progetto completo è in fondo alla guida: copialo nei tre file e compila con `g++ main.cpp dati.cpp -o demo`.

---

## 1. Divisione in tre file

**Teoria**
- `dati.h` contiene le **dichiarazioni**: `#include`, `enum`, `struct` con i **prototipi** dei metodi, prototipi delle funzioni.
- `dati.cpp` contiene le **definizioni**: inizia con `#include "dati.h"`, e i metodi si scrivono con `NomeStruct::metodo()`.
- `main.cpp` contiene `#include "dati.h"` e il `main`.
- La **include guard** (`#ifndef DATI_H / #define DATI_H / #endif`) evita che il file venga incluso due volte.
- `#include "dati.h"` con le virgolette cerca il file nel progetto; `<iostream>` con le parentesi angolari cerca nelle librerie di sistema.

Rispetto a Java/C#/Go: in C++ una funzione deve essere **dichiarata prima di essere usata**. Il `.h` serve proprio a questo.

```cpp
#ifndef DATI_H
#define DATI_H
#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <cstring>
using namespace std;

typedef enum Tcolore { ROSSO, VERDE, BLU } Tcolore;


typedef struct Tlibro {
    char titolo[20];
    int pagine;
    float prezzo;
    Tcolore colore;
    Tlibro();
    Tlibro(const char _titolo[], int _pagine, float _prezzo, Tcolore _colore);
    ~Tlibro();
    void stampa() const;
} Tlibro;

void creaLibro(Tlibro* l);   // ... altri prototipi
#endif
```

---

## 2. `enum`

**Teoria**
- `typedef enum Tcolore { ROSSO, VERDE, BLU } Tcolore;` assegna dei nomi agli interi: ROSSO=0, VERDE=1, BLU=2.
- `cout << colore` stampa **0**, non "ROSSO". All'esame si chiede **sempre** di stampare l'etichetta: serve uno `switch`.
- Da intero a enum serve il cast: `(Tcolore)2` vale BLU. Per questo l'enum casuale si ottiene con `(Tcolore)casuale(0, 2)`.
- Da enum a intero il cast non serve: `v[l.colore]` usa direttamente l'enum come indice di un array.

```cpp
const char* nomeColore(Tcolore c) {
    switch (c) {
        case ROSSO: return "ROSSO";
        case VERDE: return "VERDE";
        case BLU:   return "BLU";
        default:    return "N/A";
    }
}
int casuale(int min, int max) {            // estremi inclusi
    return rand() % (max - min + 1) + min;
}
float casualeF(float min, float max) {
    return min + (float)rand() / RAND_MAX * (max - min);
}
void creaLibro(Tlibro* l) {
    l->colore = (Tcolore)casuale(0, 2);    // enum casuale
    l->prezzo = casualeF(5.0, 40.0);       // float casuale
    cout << "Pagine [50-900]: ";
    cin >> l->pagine;
    while (l->pagine < 50 || l->pagine > 900) {   // controllo input
        cout << "Errore! Pagine [50-900]: ";
        cin >> l->pagine;
    }
    cout << "Titolo: ";
    cin >> l->titolo;                      // char[]: niente &
}
```

---

## 3. `struct` con costruttori, distruttore e `stampa`

**Teoria**
- In C++ una `struct` può avere **metodi**, come una classe con tutto `public`.
- **Costruttore a 0 parametri**: è quello usato quando scrivi `Tlibro t;`. Serve anche per `new Tlibro[dim]`, che senza di esso non compila.
- **Costruttore con parametri**: `Tlibro("Dune", 600, 15.5, ROSSO)`.
- **Distruttore** `~Tlibro()`: viene chiamato quando l'oggetto muore, cioè quando esce dal blocco o con `delete`. Se la struct fa `new` (come `s = new T[dim]`), il distruttore deve fare `delete[]`. Se non fa `new`, il distruttore è **vuoto**, ma il testo chiede comunque di scriverlo.
- **`char titolo[20]`**: non si può assegnare con `=`. Si copia con `strcpy(dest, src)` (`#include <cstring>`) e si legge con `cin >> titolo` (si ferma al primo spazio).
- `stampa() const`: il `const` promette che il metodo non modifica la struct. Compare nelle prove del 2026.

```cpp
Tlibro::Tlibro() {
    titolo[0] = '\0';
    pagine = 0;
    prezzo = 0;
    colore = ROSSO;
}
Tlibro::Tlibro(const char _titolo[], int _pagine, float _prezzo, Tcolore _colore) {
    strcpy(titolo, _titolo);
    pagine = _pagine;
    prezzo = _prezzo;
    colore = _colore;
}
Tlibro::~Tlibro() { }   // niente new dentro Tlibro: distruttore vuoto
void Tlibro::stampa() const {
    cout << titolo << " (" << nomeColore(colore) << ") PAGINE=" << pagine
         << " PREZZO=" << prezzo << endl;
}
```

---

## 4. Casuali, input controllato, passaggio per indirizzo

**Teoria**
- `srand(time(NULL));` va scritto **una sola volta**, all'inizio del `main` (`#include <ctime>`). Senza, i numeri escono uguali a ogni esecuzione.
- `rand() % (max - min + 1) + min` dà un intero tra min e max, **estremi inclusi**.
- Per un `float`: `min + (float)rand() / RAND_MAX * (max - min)`.
- Il controllo dell'input è un `while` che richiede il valore finché è fuori dall'intervallo.
- **Passaggio per indirizzo**: si chiama `creaLibro(&t)`, la funzione riceve `Tlibro* l` e usa `l->campo`, che equivale a `(*l).campo`. Le modifiche arrivano al chiamante. Se passi `Tlibro l` per valore, la funzione lavora su una **copia** e nel chiamante non cambia nulla.

La funzione `creaLibro` è riportata nella sezione 2, insieme a `casuale` e `casualeF`.

---

## 5. Lista semplicemente concatenata (8 prove su 19)

**Teoria**
- Ogni nodo contiene un dato e `next`, il puntatore al nodo successivo. La lista è il puntatore alla **testa**; la lista vuota è `NULL`.
- Ogni nodo si crea con `new` e si libera con `delete`: non c'è garbage collector.
- Le funzioni che possono cambiare la testa la **restituiscono**, e nel chiamante bisogna riassegnarla: `lista = insertFirst(lista, x);`. Se dimentichi l'assegnazione, la lista non cambia.
- Complessità: `insertFirst` e `removeFirst` costano O(1); `insertLast` e `insertOrder` costano O(n), perché scorrono la lista.
- **FIFO con lista**: si inserisce con `insertLast` e si estrae con `removeFirst`.
- **LIFO (stack) con lista**: `push` = `insertFirst`, `read` = leggere `s->dato`, `pop` = `removeFirst`.
- **Array di liste** `Tnodo* v[DIM]`: ogni elemento va messo a `NULL` prima dell'uso.
- **Schema della funzione F** ("estrai tutto e salva su file solo se…"): leggi la testa, controlla la condizione, scrivi su file, `removeFirst`, e ripeti finché la lista non è `NULL`.

```cpp
Tnodo::Tnodo() { next = NULL; }
Tnodo::Tnodo(Tlibro d, Tnodo* n) { dato = d; next = n; }
void Tnodo::stampa() const { dato.stampa(); }

Tnodo* insertFirst(Tnodo* s, Tlibro d) {
    return new Tnodo(d, s);                // il nuovo nodo punta alla vecchia testa
}
Tnodo* insertLast(Tnodo* s, Tlibro d) {
    Tnodo* nuovo = new Tnodo(d, NULL);
    if (s == NULL) return nuovo;           // lista vuota
    Tnodo* p = s;
    while (p->next != NULL) p = p->next;   // vado all'ultimo
    p->next = nuovo;
    return s;
}
Tnodo* removeFirst(Tnodo* s) {
    if (s == NULL) return NULL;
    Tnodo* tmp = s->next;
    delete s;                              // libero il nodo tolto
    return tmp;
}
Tnodo* insertOrder(Tnodo* s, Tlibro d) {   // crescente per pagine
    if (s == NULL || d.pagine < s->dato.pagine)
        return new Tnodo(d, s);            // va in testa
    Tnodo* p = s;
    while (p->next != NULL && p->next->dato.pagine <= d.pagine)
        p = p->next;
    p->next = new Tnodo(d, p->next);
    return s;
}
void stampaLista(Tnodo* s) {
    if (s == NULL) cout << "Lista vuota" << endl;
    while (s != NULL) {
        s->stampa();
        s = s->next;
    }
}
Tnodo* salvaRossi(Tnodo* s) {              // svuota + filtro + file
    FILE* fp = fopen("rossi.txt", "w");
    if (fp == NULL) {
        cout << "Errore apertura file" << endl;
        return s;
    }
    while (s != NULL) {
        Tlibro l = s->dato;                // leggo la testa
        if (l.colore == ROSSO)
            fprintf(fp, "%s (%s) PREZZO=%.2f\n", l.titolo, nomeColore(l.colore), l.prezzo);
        s = removeFirst(s);                // tolgo la testa
    }
    fclose(fp);
    return s;                              // NULL: lista vuota
}
```

---

## 6. Coda FIFO circolare con array (5 prove su 19)

**Teoria**
- FIFO significa *First In, First Out*: il primo inserito è il primo a uscire.
- Campi: `s` (array dinamico), `dim` (capienza), `n` (elementi presenti), `head` (prossimo da estrarre), `tail` (prossima posizione libera).
- È **circolare**: quando un indice arriva in fondo all'array, `% dim` lo riporta a 0. Così si riusano le celle liberate dalle `get`.
- `isEmpty` vale `n == 0`; `isFull` vale `n == dim`. È più semplice usare `n` che confrontare `head` con `tail`.
- Il costruttore fa `new Tlibro[dim]`, quindi il distruttore deve fare `delete[] s`.
- `put` e `get` costano O(1).

```cpp
TcodaFIFO::TcodaFIFO(int _dim) {
    dim = _dim; n = 0; head = 0; tail = 0;
    s = new Tlibro[dim];
}
TcodaFIFO::~TcodaFIFO() { delete[] s; }
bool TcodaFIFO::isEmpty() const { return n == 0; }
bool TcodaFIFO::isFull() const  { return n == dim; }
void TcodaFIFO::put(Tlibro d) {
    if (isFull()) return;
    s[tail] = d;
    tail = (tail + 1) % dim;               // giro circolare
    n++;
}
Tlibro TcodaFIFO::get() {
    Tlibro d;
    if (isEmpty()) return d;
    d = s[head];
    head = (head + 1) % dim;
    n--;
    return d;
}
```

---

## 7. Stack LIFO con array (4 prove su 19)

**Teoria**
- LIFO significa *Last In, First Out*: l'ultimo inserito è il primo a uscire.
- `n` è sia il numero di elementi sia **la prima cella libera**. `push` fa `s[n++] = d` (scrive, poi incrementa); `pop` fa `s[--n]` (decrementa, poi legge).
- Variante d'esame (10/02/2025, 07/07/2026): due array nella stessa struct, e il metodo riceve un enum che dice quale usare.

```cpp
TipoStack::TipoStack(int _dim) { dim = _dim; n = 0; s = new Tlibro[dim]; }
TipoStack::~TipoStack() { delete[] s; }
bool TipoStack::isEmpty() const { return n == 0; }
bool TipoStack::isFull() const  { return n == dim; }
void TipoStack::push(Tlibro d) { if (!isFull()) s[n++] = d; }
Tlibro TipoStack::pop() {
    Tlibro d;
    if (!isEmpty()) d = s[--n];
    return d;
}
```

---

## 8. Lista doppiamente concatenata (2 prove su 19)

**Teoria**
- Ogni nodo ha `prev` e `next`. Ogni inserimento o rimozione deve aggiornare **entrambi i versi**.
- In `insertFirst`, il `prev` della vecchia testa deve puntare al nuovo nodo. In `removeFirst`, il `prev` della nuova testa va messo a `NULL`.

```cpp
TnodoD::TnodoD(TnodoD* p, TnodoD* n, Tlibro d) { prev = p; next = n; dato = d; }
TnodoD* insertFirstD(TnodoD* s, Tlibro d) {
    TnodoD* nuovo = new TnodoD(NULL, s, d);
    if (s != NULL) s->prev = nuovo;        // la vecchia testa punta indietro al nuovo
    return nuovo;
}
TnodoD* removeFirstD(TnodoD* s) {
    if (s == NULL) return NULL;
    TnodoD* tmp = s->next;
    if (tmp != NULL) tmp->prev = NULL;
    delete s;
    return tmp;
}
```

---

## 9. File di testo

**Teoria**
- `FILE* fp = fopen("nome.txt", "w");`: `"w"` crea o **svuota** il file; `"a"` aggiunge in fondo; `"r"` legge.
- Controlla **sempre** `if (fp == NULL)` prima di scrivere.
- `fprintf(fp, ...)` funziona come `printf`, ma scrive sul file. Formati: `%d` int, `%u` unsigned, `%f` float, `%.2f` float con 2 decimali, `%s` char[], `%c` char.
- `fclose(fp)` alla fine.
- Se la funzione salva **un elemento per chiamata** (per esempio `saveFattura(f)` chiamata più volte), usa `"a"`. Con `"w"` resterebbe solo l'ultimo.
- In alternativa, in stile C++: `#include <fstream>`, `ofstream f("nome.txt"); f << titolo << endl; f.close();`.

L'esempio completo è `salvaRossi` nella sezione 5.

---

## 10. `new` / `delete`: cosa liberare

| Hai scritto | Liberi con |
|---|---|
| `Tnodo* p = new Tnodo(...)` | `delete p;` (dentro `removeFirst`) |
| `s = new Tlibro[dim]` (in un costruttore) | `delete[] s;` (nel distruttore) |
| `TcodaFIFO* q = new TcodaFIFO(5)` | `delete q;` (chiama anche il distruttore) |
| `TcodaFIFO* v[3]` con `v[i] = new TcodaFIFO(5)` | `for` con `delete v[i];` |
| `TipoStack* v = new TipoStack[3]` | `delete[] v;` |
| `TipoStack st(3);` (variabile normale) | niente: il distruttore parte da solo a fine blocco |

Regola: `new` va con `delete`, `new[]` va con `delete[]`. Non mischiarli.

**Attenzione:** `new TipoStack[3]` richiede un costruttore **senza parametri**. Nelle prove 190623 e 240624 la struct ha infatti anche il costruttore a 0 parametri.

---

## 11. Output del progetto d'esempio

Input da tastiera: `10`, poi `120`, poi `Iliade`.

```
--- lista ---
Emma (BLU) PAGINE=300 PREZZO=9.9
Ulisse (ROSSO) PAGINE=450 PREZZO=20
Dune (ROSSO) PAGINE=600 PREZZO=15.5
Lista vuota
--- v[VERDE] ---
Odissea (VERDE) PAGINE=500 PREZZO=12
--- FIFO ---
A (ROSSO) PAGINE=100 PREZZO=1
B (BLU) PAGINE=200 PREZZO=2
--- stack ---
B (BLU) PAGINE=200 PREZZO=2
A (ROSSO) PAGINE=100 PREZZO=1
--- lista doppia ---
Y <-> X (prev di X = Y)
Pagine [50-900]: Errore! Pagine [50-900]: Titolo: Iliade (ROSSO) PAGINE=120 PREZZO=19.5853
```
Contenuto di `rossi.txt`:
```
Ulisse (ROSSO) PREZZO=20.00
Dune (ROSSO) PREZZO=15.50
```
Il colore e il prezzo dell'ultima riga sono casuali e cambiano a ogni esecuzione.

---

## 12. Progetto completo

### dati.h
```cpp
#ifndef DATI_H
#define DATI_H
#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <cstring>
using namespace std;

typedef enum Tcolore { ROSSO, VERDE, BLU } Tcolore;

typedef struct Tlibro {
    char titolo[20];
    int pagine;
    float prezzo;
    Tcolore colore;
    Tlibro();
    Tlibro(const char _titolo[], int _pagine, float _prezzo, Tcolore _colore);
    ~Tlibro();
    void stampa() const;
} Tlibro;

/* ---- lista semplice ---- */
typedef struct Tnodo {
    Tlibro dato;
    Tnodo* next;
    Tnodo();
    Tnodo(Tlibro d, Tnodo* n);
    void stampa() const;
} Tnodo;

/* ---- coda FIFO circolare con array ---- */
typedef struct TcodaFIFO {
    int n, dim, head, tail;
    Tlibro* s;
    TcodaFIFO(int _dim);
    ~TcodaFIFO();
    bool isEmpty() const;
    bool isFull() const;
    void put(Tlibro d);
    Tlibro get();
} TcodaFIFO;

/* ---- stack LIFO con array ---- */
typedef struct TipoStack {
    int dim, n;
    Tlibro* s;
    TipoStack(int _dim);
    ~TipoStack();
    bool isEmpty() const;
    bool isFull() const;
    void push(Tlibro d);
    Tlibro pop();
} TipoStack;

/* ---- lista doppia ---- */
typedef struct TnodoD {
    Tlibro dato;
    TnodoD* prev;
    TnodoD* next;
    TnodoD(TnodoD* p, TnodoD* n, Tlibro d);
} TnodoD;

const char* nomeColore(Tcolore c);
int casuale(int min, int max);
float casualeF(float min, float max);
void creaLibro(Tlibro* l);

Tnodo* insertFirst(Tnodo* s, Tlibro d);
Tnodo* insertLast(Tnodo* s, Tlibro d);
Tnodo* removeFirst(Tnodo* s);
Tnodo* insertOrder(Tnodo* s, Tlibro d);
void stampaLista(Tnodo* s);
Tnodo* salvaRossi(Tnodo* s);

TnodoD* insertFirstD(TnodoD* s, Tlibro d);
TnodoD* removeFirstD(TnodoD* s);
#endif
```

### dati.cpp
```cpp
#include "dati.h"

/* ===== Tlibro ===== */
Tlibro::Tlibro() {
    titolo[0] = '\0';
    pagine = 0;
    prezzo = 0;
    colore = ROSSO;
}
Tlibro::Tlibro(const char _titolo[], int _pagine, float _prezzo, Tcolore _colore) {
    strcpy(titolo, _titolo);
    pagine = _pagine;
    prezzo = _prezzo;
    colore = _colore;
}
Tlibro::~Tlibro() { }   // niente new dentro Tlibro: distruttore vuoto
void Tlibro::stampa() const {
    cout << titolo << " (" << nomeColore(colore) << ") PAGINE=" << pagine
         << " PREZZO=" << prezzo << endl;
}

/* ===== utilità ===== */
const char* nomeColore(Tcolore c) {
    switch (c) {
        case ROSSO: return "ROSSO";
        case VERDE: return "VERDE";
        case BLU:   return "BLU";
        default:    return "N/A";
    }
}
int casuale(int min, int max) {            // estremi inclusi
    return rand() % (max - min + 1) + min;
}
float casualeF(float min, float max) {
    return min + (float)rand() / RAND_MAX * (max - min);
}
void creaLibro(Tlibro* l) {
    l->colore = (Tcolore)casuale(0, 2);    // enum casuale
    l->prezzo = casualeF(5.0, 40.0);       // float casuale
    cout << "Pagine [50-900]: ";
    cin >> l->pagine;
    while (l->pagine < 50 || l->pagine > 900) {   // controllo input
        cout << "Errore! Pagine [50-900]: ";
        cin >> l->pagine;
    }
    cout << "Titolo: ";
    cin >> l->titolo;                      // char[]: niente &
}

/* ===== lista semplice ===== */
Tnodo::Tnodo() { next = NULL; }
Tnodo::Tnodo(Tlibro d, Tnodo* n) { dato = d; next = n; }
void Tnodo::stampa() const { dato.stampa(); }

Tnodo* insertFirst(Tnodo* s, Tlibro d) {
    return new Tnodo(d, s);                // il nuovo nodo punta alla vecchia testa
}
Tnodo* insertLast(Tnodo* s, Tlibro d) {
    Tnodo* nuovo = new Tnodo(d, NULL);
    if (s == NULL) return nuovo;           // lista vuota
    Tnodo* p = s;
    while (p->next != NULL) p = p->next;   // vado all'ultimo
    p->next = nuovo;
    return s;
}
Tnodo* removeFirst(Tnodo* s) {
    if (s == NULL) return NULL;
    Tnodo* tmp = s->next;
    delete s;                              // libero il nodo tolto
    return tmp;
}
Tnodo* insertOrder(Tnodo* s, Tlibro d) {   // crescente per pagine
    if (s == NULL || d.pagine < s->dato.pagine)
        return new Tnodo(d, s);            // va in testa
    Tnodo* p = s;
    while (p->next != NULL && p->next->dato.pagine <= d.pagine)
        p = p->next;
    p->next = new Tnodo(d, p->next);
    return s;
}
void stampaLista(Tnodo* s) {
    if (s == NULL) cout << "Lista vuota" << endl;
    while (s != NULL) {
        s->stampa();
        s = s->next;
    }
}
Tnodo* salvaRossi(Tnodo* s) {              // svuota + filtro + file
    FILE* fp = fopen("rossi.txt", "w");
    if (fp == NULL) {
        cout << "Errore apertura file" << endl;
        return s;
    }
    while (s != NULL) {
        Tlibro l = s->dato;                // leggo la testa
        if (l.colore == ROSSO)
            fprintf(fp, "%s (%s) PREZZO=%.2f\n", l.titolo, nomeColore(l.colore), l.prezzo);
        s = removeFirst(s);                // tolgo la testa
    }
    fclose(fp);
    return s;                              // NULL: lista vuota
}

/* ===== FIFO circolare con array ===== */
TcodaFIFO::TcodaFIFO(int _dim) {
    dim = _dim; n = 0; head = 0; tail = 0;
    s = new Tlibro[dim];
}
TcodaFIFO::~TcodaFIFO() { delete[] s; }
bool TcodaFIFO::isEmpty() const { return n == 0; }
bool TcodaFIFO::isFull() const  { return n == dim; }
void TcodaFIFO::put(Tlibro d) {
    if (isFull()) return;
    s[tail] = d;
    tail = (tail + 1) % dim;               // giro circolare
    n++;
}
Tlibro TcodaFIFO::get() {
    Tlibro d;
    if (isEmpty()) return d;
    d = s[head];
    head = (head + 1) % dim;
    n--;
    return d;
}

/* ===== stack con array ===== */
TipoStack::TipoStack(int _dim) { dim = _dim; n = 0; s = new Tlibro[dim]; }
TipoStack::~TipoStack() { delete[] s; }
bool TipoStack::isEmpty() const { return n == 0; }
bool TipoStack::isFull() const  { return n == dim; }
void TipoStack::push(Tlibro d) { if (!isFull()) s[n++] = d; }
Tlibro TipoStack::pop() {
    Tlibro d;
    if (!isEmpty()) d = s[--n];
    return d;
}

/* ===== lista doppia ===== */
TnodoD::TnodoD(TnodoD* p, TnodoD* n, Tlibro d) { prev = p; next = n; dato = d; }
TnodoD* insertFirstD(TnodoD* s, Tlibro d) {
    TnodoD* nuovo = new TnodoD(NULL, s, d);
    if (s != NULL) s->prev = nuovo;        // la vecchia testa punta indietro al nuovo
    return nuovo;
}
TnodoD* removeFirstD(TnodoD* s) {
    if (s == NULL) return NULL;
    TnodoD* tmp = s->next;
    if (tmp != NULL) tmp->prev = NULL;
    delete s;
    return tmp;
}
```

### main.cpp
```cpp
#include <ctime>
#include "dati.h"

int main() {
    srand(time(NULL));                     // una volta sola

    /* lista semplice */
    Tnodo* lista = NULL;                   // SEMPRE inizializzare
    lista = insertLast(lista, Tlibro("Dune", 600, 15.5, ROSSO));
    lista = insertFirst(lista, Tlibro("Emma", 300, 9.9, BLU));
    lista = insertOrder(lista, Tlibro("Ulisse", 450, 20.0, ROSSO));
    cout << "--- lista ---" << endl;
    stampaLista(lista);
    lista = salvaRossi(lista);
    stampaLista(lista);

    /* array di liste */
    Tnodo* v[3];
    for (int i = 0; i < 3; i++) v[i] = NULL;
    Tlibro l("Odissea", 500, 12.0, VERDE);
    v[l.colore] = insertLast(v[l.colore], l);   // indice scelto dall'enum
    cout << "--- v[VERDE] ---" << endl;
    stampaLista(v[VERDE]);
    while (v[VERDE] != NULL) v[VERDE] = removeFirst(v[VERDE]);

    /* FIFO nell'heap */
    TcodaFIFO* q = new TcodaFIFO(2);
    q->put(Tlibro("A", 100, 1, ROSSO));
    q->put(Tlibro("B", 200, 2, BLU));
    q->put(Tlibro("C", 300, 3, BLU));     // piena: ignorato
    cout << "--- FIFO ---" << endl;
    while (!q->isEmpty()) q->get().stampa();   // A poi B
    delete q;

    /* stack */
    TipoStack st(3);
    st.push(Tlibro("A", 100, 1, ROSSO));
    st.push(Tlibro("B", 200, 2, BLU));
    cout << "--- stack ---" << endl;
    while (!st.isEmpty()) st.pop().stampa();   // B poi A

    /* lista doppia */
    TnodoD* d = NULL;
    d = insertFirstD(d, Tlibro("X", 100, 1, ROSSO));
    d = insertFirstD(d, Tlibro("Y", 200, 2, VERDE));
    cout << "--- lista doppia ---" << endl;
    cout << d->dato.titolo << " <-> " << d->next->dato.titolo
         << " (prev di X = " << d->next->prev->dato.titolo << ")" << endl;
    while (d != NULL) d = removeFirstD(d);

    /* crea da tastiera */
    Tlibro t;
    creaLibro(&t);
    t.stampa();
    return 0;
}
```
