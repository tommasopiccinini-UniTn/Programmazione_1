# Cose minime da ricordare

## Numeri casuali

```cpp
#include <cstdlib>   // rand, srand
#include <ctime>     // time

int main() {
    srand(time(NULL));   // UNA volta sola, all'inizio del main
    ...
}
```

```cpp
// 1. intero tra min e max (estremi inclusi)
int casuale(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// 2. enum casuale (es. 3 valori: ROSSO, VERDE, BLU)
Tcolore c = (Tcolore)(rand() % 3);

// 3. float tra min e max
float casualeF(float min, float max) {
    return min + (float)rand() / RAND_MAX * (max - min);
}
```

## Equazioni di ricorrenza

Come si legge **T(N) = a·T(N/b) + costo**:
- **a** (davanti alla T) = quante chiamate fa ogni nodo → 1 = catena, 2 o più = albero
- **N/b** o **N−1** (dentro la T) = quanti livelli → N/b: log_b N livelli · N−1: N livelli
- **+ costo** = lavoro di UN nodo, calcolato sulla sua dimensione (+N nel figlio diventa +N/b)
- costo di un livello = somma dei nodi di quel livello → poi sommi tutti i livelli
- costanti e base del log non contano: O(2N) = O(N), log₄N → log N

Escono spesso:

| Ricorrenza | Livelli | Costo dei livelli | Risultato |
|---|---|---|---|
| T(N/2) + c | log N | c, c, c… | **O(log N)** (ricerca binaria) |
| T(N/2) + N | log N | N, N/2, N/4… (somma < 2N) | **O(N)** |
| 2T(N/2) + c | log N | c, 2c, 4c… (somma ≈ 2N) | **O(N)** |
| 2T(N/2) + N | log N | N, N, N… | **O(N log N)** (MergeSort) |
| 4T(N/4) + N | log N | N, N, N… | **O(N log N)** |
| T(N−1) + c | N | c, c, c… | **O(N)** (fattoriale) |

Escono meno:

| Ricorrenza | Livelli | Costo dei livelli | Risultato |
|---|---|---|---|
| T(N−1) + N | N | N, N−1, N−2… (somma ≈ N²/2) | **O(N²)** (InsertSort) |
| 2T(N−1) + c | N | c, 2c, 4c… (raddoppia per N livelli) | **O(2ᴺ)** (Hanoi, Fibonacci ricorsivo) |

## InsertSort e MergeSort

| Algoritmo | Come funziona | Migliore | Peggiore |
|---|---|---|---|
| **InsertSort** | Come le carte in mano: la parte sinistra è già ordinata, prendi il prossimo elemento e lo fai scorrere a sinistra fino al suo posto | **O(N)**, array già ordinato | **O(N²)**, array ordinato al contrario |
| **MergeSort** | Dividi a metà fino a pezzi da 1, poi fondi a due a due prendendo ogni volta il più piccolo dei due primi | **O(N log N)** | **O(N log N)**: sempre, divide e fonde comunque tutto |

Esempio di InsertSort: `[6, 1, -1]` → `[1, 6, -1]` → `[-1, 1, 6]`
