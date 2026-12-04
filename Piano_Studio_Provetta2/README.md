# Piano di studio – Seconda Prova Teorica PROG1

Fonte: analisi di tutte le prove teoriche in `Prove_Teoriche/` (62 prove, 2014–2026) e del ripasso `Esercitazioni/E23 EsameTeoricoProvetta2.pdf`.

## Formato della prova (dalle due seconde provette disponibili)

| | 20/12/2024 | 19/12/2025 |
|---|---|---|
| Durata / punti | 50 min / 6 punti | 50 min / 6 punti |
| Lista concatenata | inserimento ordinato | conta occorrenze (`cerca`) |
| Alberi | costruisci ABR + cammino, altezza, 4 visite | visite pre/post/in di albero dato |
| Ricorsione | scrivi `pot(m,n)` + O() | traccia output di `funRic(11)` |
| Complessità | O() della funzione ricorsiva | ricorrenza T(N)=T(N/2)+2 con albero di ricorsione |
| Altro | tipo `FILE`; tracing con puntatori e matricola | InsertSort passo-passo; struct con `new[]` + distruttore |

Le domande sono a esercizi brevi (~1 punto l'una): niente programmi lunghi, ma **codice a mano su carta**.

## Stima delle probabilità

Frequenza = in quante prove compare l'argomento (tutte le 62 / 22 prove teoriche recenti 2022–26 / 2 seconde provette).

| Argomento | Frequenza | Stima |
|---|---|---|
| Alberi binari / ABR: costruzione + visite + altezza + cammino | 50/62 · 18/22 · 2/2 | **sicuro** |
| Liste semplicemente concatenate (struct `Tnodo`) | 40/62 · 11/22 · 2/2 | **sicuro** |
| Complessità: O/Ω/Θ, equazioni di ricorrenza | 38/62 · 15/22 · 2/2 | **sicuro** |
| Ricorsione (scrivere o tracciare) | 21/62 · 6/22 · 2/2 | **quasi sicuro** |
| Tracing output con puntatori (`*d`, passaggio per indirizzo) | 47/62 · 19/22 · 2/2 (tracing) | **molto probabile** |
| Allocazione dinamica `new`/`delete`, distruttori | 16/62 · 8/22 · 1/2 | **probabile** |
| Ordinamenti (InsertSort, MergeSort, Bubble) | 17/62 · 7/22 · 1/2 | **probabile** |
| Pile (LIFO) e code (FIFO) | 32/62 · 8/22 · 1/2 | **probabile** |
| File (`FILE*`, `fopen`, `fstream`) | 34/62 · 5/22 · 1/2 | possibile |
| Stringhe / `char` | 37/62 · 6/22 · 0/2 | bassa come domanda a sé (compare dentro altri esercizi) |

## Piano per argomento (in ordine di priorità)

### 1. Alberi binari e ABR — sicuro
- Costruire un ABR dalla sequenza **nell'ordine dato**; attenzione alla regola sui duplicati (SX o DX: lo dice il testo, cambia di prova in prova).
- Visite: pre-ordine, in-ordine, post-ordine, level-ordine.
- **Altezza** = livello massimo (radice = livello 0).
- **Lunghezza del cammino** = somma dei livelli di tutti i nodi.
- Variante recente (appelli 2026): visita in-ordine di un albero NON BST → con quella sequenza costruisci un BST → visite.
- Vero/falso su ABR: struttura dipende dall'ordine di inserimento, altezza non sempre log₂n, ricerca O(log n) solo se bilanciato.
- Inserimento e cancellazione nodo (sostituto = successore in-ordine).
- Materiale: `Esercitazioni/22.1 AlberiSimulazione.pdf`, `22.2 AlberiBinari.cpp`, `22.3 AlberiBinari_Parent.cpp`, `13.1 Esercizi-ComplessitaABR.pdf`.

### 2. Liste semplicemente concatenate — sicuro
Saper scrivere **a mano**, con `typedef struct Tnodo { int n; Tnodo* next; } Tnodo;`:
- inserimento in testa, in coda, **ordinato crescente**;
- ricerca / conteggio occorrenze;
- rimozione in testa e in coda;
- stampa, lunghezza, inversione (anche usando solo `insertFirst`, `removeFirst`, `getFirst`…);
- liste doppiamente concatenate (`prev`/`next`): inserimento e rimozione.
- Materiale: `E17.1 ListeConcatenateOrdinate.pdf`, `E17.4`, `E17.5`, `E18.3`, `E21.1 ListeDoppiamenteConcatenate.pdf`, `lab17-EsempiProveConListe.zip`.

### 3. Complessità — sicuro
- Definizioni di O, Ω, Θ.
- O() di funzioni iterative (cicli annidati, caso migliore e peggiore) e ricorsive.
- **Equazioni di ricorrenza con albero di ricorsione**, almeno questi tre schemi:
  - T(N)=T(N/2)+c → O(log N)
  - T(N)=T(N/2)+N → O(N)
  - T(N)=2T(N/2)+N → O(N log N)
- Complessità di ricerca sequenziale e binaria, e degli ordinamenti.
- Materiale: `E23 EsameTeoricoProvetta2.pdf` (slide 13–18 risolvono le ricorrenze passo-passo).

### 4. Ricorsione — quasi sicuro
- Scrivere funzioni ricorsive brevi: potenza, somma di un array, fattoriale, conteggio.
- **Tracciare l'output** di funzioni con stampa prima e dopo la chiamata ricorsiva (lo stack si "srotola" al contrario). Esempi: `funRic(11)` (19/12/2025), `charRev` (2026).
- Tracciare le chiamate di `mergesort` (left, center, right).
- Materiale: `Lezioni mirate teoria/Ricorsione/Ricorsione.md`.

### 5. Puntatori e tracing — molto probabile
- `*` e `&`, passaggio per indirizzo (`int* d` e `(*d)++`), array come parametro (non viene copiato).
- Variabile globale oscurata da una locale con lo stesso nome (trappola fissa negli esercizi con la matricola).
- Aritmetica dei puntatori, puntatore doppio, `sizeof`.
- Allenati a eseguire a mano gli esercizi "scrivi l'output" usando le cifre della tua matricola.
- Materiale: `Lezioni mirate teoria/Puntatori/Puntatori.md` + svg, `E13.1`, `E19.0 DettagliAllocazione.pdf`.

### 6. Allocazione dinamica — probabile
- `new` / `delete`, `new[]` / `delete[]`; matrice dinamica (`int**`).
- Costruttore e **distruttore** dentro una `struct` (es. `TipoCoda` del 19/12/2025).
- Differenze tra allocazione statica, automatica (stack) e dinamica (heap).
- Materiale: `E15.1 AllocazioneDinamicaMemoria.pdf`, `E16.1 CostruttoriStruttura.pdf`.

### 7. Ordinamenti — probabile
- InsertSort: scrivere l'array **dopo ogni inserimento**; Θ(n²) nel caso peggiore, motivato.
- MergeSort: sequenza delle chiamate ricorsive; O(n log n).
- BubbleSort/SelectionSort: almeno l'idea e la complessità.

### 8. Pile e code — probabile
- LIFO (push/pop) e FIFO (enqueue/dequeue) realizzate con array e con liste.
- Complessità delle operazioni (push/pop O(1)).
- Materiale: `E18.1 LIFOConListe.pdf`, `E18.2 FIFOConListe.pdf`, `E19.1 FIFOConArray.pdf`, `E20.1 LIFOStackConArray.pdf`.

### 9. File — possibile
- Cosa contiene il tipo `FILE`; `fopen` e le modalità (`r`, `w`, `a`, `r+`…), `fclose`, `feof`, `fread`/`fwrite`.
- La trappola `while(!feof(fp))` che stampa l'ultimo dato due volte.
- `fstream`: `.close()`, `getline`, `.eof()`; file di testo vs file binario.
- Materiale: `Lezioni mirate teoria/Gestione_File/Gestione_File.md`, `E14.1 Files.pdf`.

### 10. Stringhe — bassa
- Array di `char` terminati da `'\0'`, `strlen`/`strcpy`/`strcmp`. Basta un ripasso veloce.
- Materiale: `Lezioni mirate teoria/Stringhe/Stringhe.md`.

## Note per chi viene da COBOL/PHP/C#/Java/Go
- **Liste e alberi** non hanno nulla di "di libreria": vanno scritti a mano con `struct` + puntatori, come in Go con `*Node`.
- **Nessun garbage collector**: ogni `new` richiede il suo `delete` (`new[]` → `delete[]`). In Go/Java/C# non ci pensavi mai; qui è materia d'esame.
- **`struct` in C++ può avere costruttore e distruttore** (`~TipoCoda()`), a differenza della `struct` di Go.
- **Array passato a funzione = puntatore**: la funzione modifica l'originale (come una slice in Go, non come un array di Go).
- **Puntatori come in Go più aritmetica**: `p+1` avanza di `sizeof(tipo)` byte; Go questo non lo permette.
- **`printf`/`scanf` e `cout`** convivono negli esercizi: leggili entrambi senza esitare.

## Ordine di ripasso consigliato
1. Alberi + visite (tante sequenze a mano, controlla sul simulatore BST).
2. Liste: scrivi a mano le 6 funzioni base finché non escono senza errori.
3. Ricorrenze e O() (i tre schemi sopra).
4. Ricorsione: tracing + scrittura.
5. Tracing con puntatori sulle prove `20122024 2_ProvaTeorica` e `140126`, usando la tua matricola.
6. `new`/`delete` + distruttore, InsertSort/MergeSort, pile e code.
7. File e stringhe, se resta tempo.
8. Simulazione finale: `20122024 2_ProvaTeorica` e `19122025 2_ProvaTeorica` in 50 minuti cronometrati.
