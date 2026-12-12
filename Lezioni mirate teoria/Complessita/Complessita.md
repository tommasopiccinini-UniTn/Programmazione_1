# Complessità computazionale — Programmazione 1

## Indice

- [1. Che cos'è T(n)](#1-che-cosè-tn)
- [2. Classi di complessità](#2-classi-di-complessità)
- [3. Caso peggiore, medio, migliore](#3-caso-peggiore-medio-migliore)
- [4. Notazioni O, Ω, Θ](#4-notazioni-o-ω-θ)
   - [Esempi delle slide](#esempi-delle-slide)
- [5. Quanto n si riesce a gestire](#5-quanto-n-si-riesce-a-gestire)
- [6. Ricerca](#6-ricerca)
   - [Ricerca sequenziale, array non ordinato](#ricerca-sequenziale-array-non-ordinato)
   - [Ricerca sequenziale, array ordinato](#ricerca-sequenziale-array-ordinato)
   - [Ricerca binaria (dicotomica)](#ricerca-binaria-dicotomica)
- [7. Insertion Sort: calcolo diretto di T(n)](#7-insertion-sort-calcolo-diretto-di-tn)
- [8. Due esercizi di calcolo diretto (13.1)](#8-due-esercizi-di-calcolo-diretto-131)
   - [Matrice simmetrica](#matrice-simmetrica)
   - [Selection Sort](#selection-sort)
- [9. Merge Sort ed equazioni di ricorrenza](#9-merge-sort-ed-equazioni-di-ricorrenza)
   - [Divide et impera](#divide-et-impera)
   - [Metodo dell'albero di ricorsione](#metodo-dellalbero-di-ricorsione)
   - [Esercizi delle slide con l'albero di ricorsione](#esercizi-delle-slide-con-lalbero-di-ricorsione)
- [10. Metodo della sostituzione (induzione)](#10-metodo-della-sostituzione-induzione)
- [11. Alberi binari di ricerca (ABR)](#11-alberi-binari-di-ricerca-abr)
- [12. Riepilogo degli ordinamenti (11.3)](#12-riepilogo-degli-ordinamenti-113)

## 1. Che cos'è T(n)

**T(n)** è il numero di passi (istruzioni) che un algoritmo esegue, in funzione della taglia **n** dell'input. Si possono misurare anche altre risorse, come la memoria.

- Lo stesso problema può essere risolto da algoritmi diversi, e ognuno ha la sua T(n).
- **Complessità di un problema** = la T(n) del miglior algoritmo che lo risolve.

**Perché conta più l'algoritmo del computer** (esempio delle slide, ordinare n = 10⁶ numeri):

| | Computer A | Computer B |
|---|---|---|
| Istruzioni al secondo | 10⁹ (100 volte più veloce) | 10⁷ |
| Algoritmo | 2n² | 50 n log₂n |
| Tempo | 2·10¹² / 10⁹ = **2000 s** | 50·10⁶·20 / 10⁷ ≈ **100 s** |

B è 100 volte più lento ma finisce prima, perché n log n cresce molto meno di n².

**Cosa conta in T(n):**
- l'andamento per n grande;
- i termini che crescono più in fretta;
- le costanti sono irrilevanti.

Esempio delle slide: T(n) = 1 + n + n² + log n. Per n grande conta solo n².

## 2. Classi di complessità

Dalla più bassa alla più alta, a meno di costanti:

| Classe | Funzioni |
|---|---|
| bassa | 1, log n, n |
| media | n log n, n², n³ |
| alta | 2ⁿ e oltre |

**1 (costante)**: il costo non dipende da n, ma da una costante C.

## 3. Caso peggiore, medio, migliore

Due input della **stessa taglia** possono richiedere tempi diversi.

Esempio: cercare 12, 9 e 8 in `[12 0 2 9 4 2 8]` richiede rispettivamente 1, 4 e 7 confronti.

Per questo si distinguono tre casi:
- **caso peggiore**: l'input più sfavorevole;
- **caso medio**: la stima su un campione di input statisticamente rappresentativo;
- **caso migliore**: l'input più favorevole.

## 4. Notazioni O, Ω, Θ

Approssimano una T(n) dall'alto, dal basso o "all'incirca".

**O grande, limite superiore.** f(n) = O(g(n)) se esistono una costante c > 0 e un n₀ tali che f(n) ≤ c·g(n) per ogni n ≥ n₀ ("a destra di n₀").
- Si legge "f è o grande di g".
- O(g) è un *limite superiore asintotico* della complessità.

Esempio delle slide: f(n) = 2n² + 5n + 5 = O(n²), perché 2n² + 5n + 5 ≤ 3n² per n > 7 (c = 3).

**Ω, limite inferiore.** f(n) = Ω(g(n)) se esistono c > 0 e n₀ tali che f(n) ≥ c·g(n) per ogni n ≥ n₀.
- Ω(g) è un *limite inferiore asintotico*.

**Θ, limite stretto.** f(n) = Θ(g(n)) se esistono c₁, c₂ > 0 e n₀ tali che c₁·g(n) ≤ f(n) ≤ c₂·g(n) per ogni n ≥ n₀.
- Θ limita f sia sopra sia sotto: "l'esecuzione non è più veloce di… e non è più lenta di…".
- Non è un'uguaglianza ma un "è più o meno come".

Esempio delle slide: T(n) = a + bn + cn² è Θ(n²), perché sta tra c₁n² e c₂n² per n > n₀.

**Non confondere le due cose:**
- **caso peggiore, medio e migliore** dicono *quale input* si considera;
- **O, Ω e Θ** dicono *come si approssima* la T(n) di quel caso.

### Esempi delle slide

| Operazione | Complessità |
|---|---|
| push in uno stack, qualsiasi caso | Θ(1) |
| inserimento in una coda FIFO con array circolare, qualsiasi caso | Θ(1) |
| ricerca sequenziale in array non ordinato, caso peggiore | Θ(n) |
| ricerca sequenziale in array non ordinato, caso medio | Θ(n) |

Lo stack (10.1) ha push e pop a tempo costante sia con l'array sia con la lista concatenata: il numero di istruzioni non dipende dalla dimensione dello stack.

## 5. Quanto n si riesce a gestire

Se un computer esegue X operazioni al secondo, il massimo n gestibile si trova risolvendo T(n) = X:

| T(n) \ X | 2³⁰ | 2³⁶ | 2⁴² | 2⁴⁸ |
|---|---|---|---|---|
| n | 2³⁰ | 2³⁶ | 2⁴² | 2⁴⁸ |
| n² | 2¹⁵ | 2¹⁸ | 2²¹ | 2²⁴ |
| 2ⁿ | 30 | 36 | 42 | 48 |
| n! | 12 | 14 | 15 | 17 |
| nⁿ | 9 | 10 | 11 | 13 |

Con un algoritmo esponenziale, un computer 2¹⁸ volte più veloce sposta n solo da 30 a 48.

Fibonacci ricorsivo sta vicino alla riga 2ⁿ: è Θ(φⁿ) con φ ≈ 1,618 (vedi §10).

## 6. Ricerca

### Ricerca sequenziale, array non ordinato

Confronta la chiave con ogni elemento, uno alla volta.

| Caso | Confronti | Esempio, cercando in `21 3 15 6 7 11 5 18` |
|---|---|---|
| migliore | 1 | 21, il primo |
| medio | n/2 | 6, a metà |
| peggiore | n | 18, l'ultimo, oppure un valore assente |

Se vanno restituite **tutte** le occorrenze, l'array va scorso per intero.

**Variante con sentinella.** Si mette la chiave in fondo all'array (`item[count] = key`), così il ciclo non deve più controllare `t < count`:

```c
for (t = 0; key != item[t]; ++t);
```

- Si fa 1 confronto per elemento invece di 2.
- Si risparmia solo sulla costante: casi peggiore, medio e migliore restano uguali.

### Ricerca sequenziale, array ordinato

Ci si ferma appena l'elemento corrente è **più grande** della chiave, perché da lì in poi non può esserci.

```c
while (t < count && key >= item[t]) {
    if (key == item[t]) return t;
    t++;
}
return -1;
```

### Ricerca binaria (dicotomica)

Funziona solo su un array **ordinato** con accesso casuale, come cercare una parola nel dizionario.

- Si confronta la chiave con l'elemento centrale, `mid = (bottom + top) / 2`.
- Se la chiave è minore si scarta la metà destra (`top = mid - 1`), se è maggiore la sinistra (`bottom = mid + 1`).

| Caso | Confronti |
|---|---|
| migliore | 1 (la chiave è al centro) |
| medio | log₂n |
| peggiore | log₂n |

## 7. Insertion Sort: calcolo diretto di T(n)

Funziona come ordinare le carte in mano: si prende una carta alla volta e la si inserisce al posto giusto tra quelle già ordinate, confrontandola da destra verso sinistra.

```c
InsertionSort(A) {
    n = DimensioneArray(A);
    for (j = 1; j < n; j++) {                 // c1 · n
        x = A[j];                             // c2 · (n-1)
        i = j - 1;                            // c3 · (n-1)
        while (i >= 0 && x < A[i]) {          // c4 · Σ tj
            A[i+1] = A[i];                    // c5 · Σ (tj - 1)
            i = i - 1;                        // c6 · Σ (tj - 1)
        }
        A[i+1] = x;                           // c7 · (n-1)
    }
}
```

**Il metodo:**
- ogni riga ha un costo costante cᵢ, moltiplicato per il numero di volte che viene eseguita;
- **tⱼ** è il numero di volte che si valuta la condizione del while per un certo j, cioè quanti confronti servono per inserire la carta j.

T(n) = c₁n + c₂(n−1) + c₃(n−1) + c₄Σtⱼ + c₅Σ(tⱼ−1) + c₆Σ(tⱼ−1) + c₇(n−1)

**Caso migliore: tⱼ = 1.**
- L'array è già ordinato e il while fallisce subito.
- Tutte le somme diventano n−1, quindi T(n) = a·n + b, **lineare**.

**Caso peggiore: tⱼ = j.**
- L'array è ordinato al contrario, per esempio `8 7 6 5 4 3 2 1`, e ogni carta va spostata fino in fondo.
- Servono le due somme (j da 2 a n):
  - Σ j = n(n+1)/2 − 1
  - Σ (j−1) = n(n−1)/2
- Quindi T(n) = a·n² + b·n + c, cioè **Θ(n²)**.

**Caso medio: tⱼ = (j+1)/2.** In media ogni carta va inserita a metà. Si ottiene ancora un polinomio di grado 2, quindi **Θ(n²)**.

**Teorema.** Ogni algoritmo di ordinamento che:
- lavora **sul posto** (un unico array), e
- confronta e scambia solo elementi **consecutivi**

costa **Ω(n²)** nel caso peggiore. Per fare meglio bisogna scambiare elementi lontani tra loro, come fa Merge Sort.

## 8. Due esercizi di calcolo diretto (13.1)

### Matrice simmetrica

```c
int sim = 1, i = 0, j = 0;
while (i < n && sim == 1) {
    j = i + 1;
    while (j < n && sim == 1) {
        if (matquadra[i][j] != matquadra[j][i]) sim = 0;
        j++;
    }
    i++;
}
```

**Caso migliore: Θ(1).** Succede quando matquadra[0][1] ≠ matquadra[1][0]: si esce subito.

**Caso peggiore: Θ(n²).** Succede quando la matrice è simmetrica, oppure quando l'unica differenza è all'ultima coppia (i = n−2, j = n−1).
- Il ciclo interno fa (n−1) + (n−2) + … + 1 = n(n−1)/2 giri.
- Si trascurano i termini lineari e si raccolgono le costanti cᵢ in una sola c.

### Selection Sort

- Si cerca il minimo di tutto l'array e lo si mette in prima posizione.
- Poi si cerca il minimo dei restanti n−1 e lo si mette in seconda posizione.
- Si continua così fino agli ultimi due elementi.

È un algoritmo semplice ma inefficiente. La ricerca del minimo scorre sempre tutto il pezzo rimasto, qualunque sia l'input: (n−1) + (n−2) + … + 1 confronti, quindi **Θ(n²) sia nel caso migliore sia nel caso peggiore**.

## 9. Merge Sort ed equazioni di ricorrenza

### Divide et impera

1. **Divide**: si divide la sequenza di n elementi in due da n/2.
2. **Impera**: si ordinano le due metà ricorsivamente.
3. **Combina**: si fondono (merge) le due metà ordinate.

Per un algoritmo divide et impera vale in generale:

```
T(n) = Θ(1)                       se n ≤ n₀  (caso base)
T(n) = a·T(n/b) + D(n) + C(n)     se n > n₀
```

- a = numero di sottoproblemi;
- n/b = dimensione di ogni sottoproblema;
- D(n) = costo per dividere;
- C(n) = costo per combinare.

Nel Merge Sort:
- a = b = 2;
- D(n) = Θ(1) (calcolare la metà);
- C(n) = Θ(n), perché merge su n elementi è lineare.

Quindi **T(n) = 2T(n/2) + Θ(n)**.

### Metodo dell'albero di ricorsione

> ## ⭐ LA FORMULA UNICA, valida per tutti gli alberi e le catene
>
> Per **T(N) = a · T(N/b) + f(N)**:
>
> ### T(N) = Σ (da i = 0 a log_b N) di  aⁱ · f(N / bⁱ)
>
> - **i** = numero del livello (0 = radice)
> - **aⁱ** = quanti nodi ci sono al livello i
> - **f(N / bⁱ)** = quanto costa UN nodo del livello i: nella f, al posto di N metti la dimensione del nodo
> - **log_b N** = numero di livelli
>
> ### Come trovo il risultato: guardo il costo dei livelli
>
> Il risultato è sempre la **SOMMA** dei costi dei livelli. Moltiplicare per il numero di livelli è solo una scorciatoia, e vale **solo** se i livelli costano tutti uguale.
>
> **1. Livelli tutti UGUALI** → costo di un livello × numero di livelli. Qui il log RESTA nel risultato.
> - 2T(N/2) + N: livello i = 2ⁱ · N/2ⁱ = **N** → N · log N = **Θ(N log N)** (MergeSort)
> - 4T(N/2) + N²: livello i = 4ⁱ · (N/2ⁱ)² = 4ⁱ · N²/4ⁱ = **N²** → **Θ(N² log N)**
> - T(N/2) + 1: livello i = 1 · 1 = **1** → 1 · log N = **Θ(log N)** (ricerca binaria)
>
> **2. Livelli che CALANO** → NON si moltiplica per log N. Domina il **primo livello**, cioè il costo della radice f(N): le righe sotto aggiungono sempre meno e la somma resta sotto una costante × f(N).
> - 3T(N/3) + N²: livello i = 3ⁱ · (N/3ⁱ)² = 3ⁱ · N²/9ⁱ = **N²/3ⁱ** → N², N²/3, N²/9, … → **Θ(N²)**
> - T(N/2) + N: livello i = N/2ⁱ → N, N/2, N/4, … (somma < 2N) → **Θ(N)**
>
> **3. Livelli che CRESCONO** → NON si moltiplica per log N. Domina l'**ultimo livello**, cioè il numero di foglie (ogni foglia costa T(1), una costante).
> - 2T(N/2) + 1: livello i = 2ⁱ → 1, 2, 4, …, N (somma 2N − 1) → foglie 2^(log₂N) = N → **Θ(N)**
> - 4T(N/2) + N: livello i = 4ⁱ · N/2ⁱ = **2ⁱ·N** → N, 2N, 4N, … → foglie 4^(log₂N) = N² → **Θ(N²)**
>
> Per capire in quale caso sei, calcola il costo del livello i: **aⁱ · f(N/bⁱ)**. Se la i sparisce sono uguali; se resta al denominatore calano; se resta al numeratore crescono.
>
> Le due regole per togliere il log dall'esponente:
> - **a^(log_a N) = N**, per esempio 2^(log₂N) = N
> - **a^(b·c) = (a^b)^c**, per esempio 4^(log₂N) = 2^(2·log₂N) = (2^(log₂N))² = N²

Si assume n potenza di 2. I passi sono quattro:
1. il numero di **foglie**;
2. il numero di **livelli**;
3. il costo di **ciascun livello** (la somma dei suoi nodi);
4. la **somma** dei costi di tutti i livelli.

```
              cn                     → cn
         cn/2     cn/2               → cn
      cn/4 cn/4 cn/4 cn/4            → cn
       c  c  c  c ... c  c           → cn   (n foglie)
```

- **Foglie:** n (con n = 2 sono 2, con n = 4 sono 4, …).
- **Livelli:** log₂n + 1. Si dimostra per induzione:
  - con n = 1 c'è 1 livello;
  - passando da n = 2ⁱ a 2ⁱ⁺¹ si aggiunge un livello.
- **Costo per livello:** il livello i ha 2ⁱ nodi da c·n/2ⁱ, quindi costa sempre cn.
- **Totale:** T(n) = cn(log n + 1) = cn log n + cn = **Θ(n log n)**.

### Esercizi delle slide con l'albero di ricorsione

| Ricorrenza | Costo dei livelli | Risultato |
|---|---|---|
| 2T(n/2) + 1 | 1, 2, 4, …, n: serie geometrica di ragione 2 | 2n − 1 = **Θ(n)** |
| 2T(n/2) + 2 | 2, 4, 8, …: serie geometrica di ragione 2 | 4n − 2 = **Θ(n)** |
| 4T(n/2) + n | n, 2n, 4n, …, n² (foglie: 4^(log n) = n²) | **Θ(n²)** |
| 3T(n/2) + n² | n², (3/4)n², (3/4)²n², … | **Θ(n²)** |
| 3T(n/4) + cn² | cn², (3/16)cn², (3/16)²cn², … | **O(n²)** |

**Come si leggono:**
- **4T(n/2) + n**:
  - il nodo radice costa n;
  - al livello 1 ci sono 4 nodi da n/2, quindi 2n;
  - al livello 2 ci sono 16 nodi da n/4, quindi 4n.

  Il costo **cresce** di livello in livello e domina l'ultimo, cioè le foglie: 4^(log₂n) = n^(log₂4) = n². La somma 2ⁱ·n è una serie geometrica che vale circa n², quindi Θ(n²).
- **3T(n/2) + n²**:
  - il livello 1 ha 3 nodi da (n/2)² = n²/4, quindi (3/4)n²;
  - il costo **cala** a ogni livello, con ragione q = 3/4 < 1.

  La serie converge: Σqⁱ ≤ 1/(1−q) = 4, quindi T(n) ≤ 4n², e domina il primo livello: Θ(n²).
- **3T(n/4) + cn²**:
  - il livello 1 ha 3 nodi da c(n/4)², quindi (3/16)cn²;
  - la ragione è 3/16 < 1, quindi la serie converge: T(n) ≤ (16/13)cn² + Θ(n^(log₄3)) = O(n²).
  - Le foglie sono 3^(log₄n) = n^(log₄3), meno di n.
- **2T(n/2) + 1**: i livelli costano 1, 2, 4, …, n e la somma 1 + 2 + … + n fa 2n − 1.

In sintesi:
- costi dei livelli che **crescono** → domina l'ultimo livello;
- costi **uguali** → costo di un livello × numero di livelli (Merge Sort);
- costi che **calano** → domina il primo livello.

## 10. Metodo della sostituzione (induzione)

Si "indovina" la soluzione, oppure è data dal testo, e la si dimostra per induzione: caso base, poi caso induttivo usando l'ipotesi sui valori più piccoli.

**Merge Sort.** Si vuole dimostrare T(n) ≤ c·n log n.
- Ipotesi induttiva: T(n/2) ≤ c(n/2)log(n/2).
- T(n) = 2T(n/2) + c′n ≤ cn(log n − log 2) + c′n = cn log n − cn + c′n ≤ cn log n, se c ≥ c′.

**Torre di Hanoi.** T(n) = 2T(n−1) + 1: due spostamenti di n−1 dischi, più una mossa.
- Si vuole dimostrare che T(n) = 2ⁿ − 1.
- Caso base: T(1) = 1 = 2¹ − 1.
- Caso induttivo: se T(n−1) = 2ⁿ⁻¹ − 1, allora T(n) = 2(2ⁿ⁻¹ − 1) + 1 = 2ⁿ − 1.
- Quindi Θ(2ⁿ).

**Fibonacci ricorsivo.** T(n) = T(n−1) + T(n−2) + Θ(1).
- Si intuisce che sia esponenziale, Θ(φⁿ), con φ = (1+√5)/2 (sezione aurea).
- Si dimostra T(n) ≤ cφⁿ − 1 usando φ² = φ + 1:
  - cφⁿ⁻¹ + cφⁿ⁻² = cφⁿ⁻²(φ + 1) = cφⁿ⁻²·φ² = cφⁿ;
  - quindi O(φⁿ). Allo stesso modo si dimostra Ω(φⁿ).

**Visita di un ABR** (preordine, inordine, postordine) con n nodi.
- Il sottoalbero sinistro ha k nodi, il destro n−k−1. La ricorrenza è:
  - T(0) = c
  - T(n) = T(k) + d + T(n−k−1)
- Si verifica che T(n) = (c+d)n + c:
  - caso base: T(0) = c;
  - caso induttivo: (c+d)k + c + d + (c+d)(n−k−1) + c = (c+d)n + c.
- Quindi la visita costa **Θ(n)**.

## 11. Alberi binari di ricerca (ABR)

**Altezza h** = la distanza massima tra la radice e una foglia. Con un solo nodo h = 0.

Si calcola ricorsivamente, con una visita in postordine:

```
HeightComp(x):
    if x == NULL return -1
    return max(HeightComp(left[x]), HeightComp(right[x])) + 1
```

| Operazione | Complessità (caso peggiore) |
|---|---|
| ricerca di una chiave | O(h) |
| minimo, massimo | O(h) |
| successore | O(h) |
| visita completa | Θ(n) |

- Ricerca, minimo, massimo e successore seguono **un solo cammino**, che scende o sale nell'albero: costano O(h). È la stessa idea della ricerca binaria.
- La visita tocca **tutti** i nodi: costa Θ(n).

h dipende dalla forma dell'albero. Con le stesse chiavi {1, 4, 5, 10, 16, 17, 21} si possono disegnare ABR alti da 2 (bilanciato) a 6 (tutti in fila). Nell'esercizio delle slide se ne disegna uno di altezza 5.

## 12. Riepilogo degli ordinamenti (11.3)

| Algoritmo | Caso medio | Caso peggiore |
|---|---|---|
| Bubble Sort | O(n²) | O(n²) |
| Insertion Sort | O(n²) | O(n²) |
| Selection Sort | Θ(n²) | Θ(n²) |
| Quick Sort | O(n log n) | O(n²) |
| Merge Sort | O(n log n) | O(n log n) |
| Counting, Radix, Bucket Sort | lineare | lineare |

- **Teorema:** ogni ordinamento basato su confronti costa **Ω(n log n)** nel caso peggiore. Merge Sort è quindi asintoticamente ottimale: nessun algoritmo dello stesso tipo è più veloce.
- **Counting, Radix e Bucket Sort** non si basano solo sui confronti, per questo possono essere lineari.
