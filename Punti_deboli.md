# Riassunto e punti deboli

## Riassunto

- **Materiali su GitHub**:
  - piano di studio per la seconda provetta
  - analisi delle prove pratiche con teoria ed esempi
  - "cose minime da ricordare" (rand e srand, equazioni di ricorrenza)
  - quiz web su GitHub Pages con tutte le domande delle prove teoriche
- **Quiz**: testo originale della prova, codice formattato, pulsante Info con i concetti usati.
- **Argomenti visti**: complessità e ricorrenze, liste, pile e code, puntatori, memoria dinamica, rand, notazioni O/Ω/Θ.

## Punti deboli (in ordine di priorità)

### 1. Equazioni di ricorrenza
- Una frazione dentro la T (N/2) **non** porta sempre a un log nel risultato: il log compare solo quando **tutti i livelli costano uguale**.
- Il costo di un nodo si calcola sulla sua dimensione: in 2T(N/2) + N², un figlio costa (N/2)² = **N²/4**, non N²/2.
- Il costo di un livello è la **somma dei suoi nodi**, e non è sempre N:
  - costi che calano (N, N/2, N/4…): domina il primo livello, quindi O(N)
  - costi che crescono: domina l'ultimo livello
  - costi tutti uguali: costo di un livello × numero di livelli

### 2. Notazioni O, Ω, Θ
- **O(g)**: tetto. Esistono c > 0 e n₀ tali che T(n) ≤ c·g(n) per ogni n ≥ n₀.
- **Ω(g)**: pavimento. Stessa definizione con ≥.
- **Θ(g)**: entrambi. c₁·g(n) ≤ T(n) ≤ c₂·g(n) per ogni n ≥ n₀.
- Esempio: 3n² + 5n + 7 è Θ(n²). È anche O(n³) (vero ma largo), non è O(n).

### 3. Puntatori passati alle funzioni
- `Tnodo* s` è un puntatore passato **per valore**: la funzione riceve una copia dell'indirizzo.
  - `s->dato = 5;` modifica il nodo, e il chiamante lo vede.
  - `s = new Tnodo(d, s);` cambia solo la copia: il chiamante non lo vede (e c'è un memory leak).
- Per cambiare la testa:
  - `void insertFirst(Tnodo*& s, Tdato d)`, oppure
  - `testa = insertFirst(testa, d);` con la funzione che restituisce la nuova testa.

### 4. Pile e code
- La coda circolare torna a 0 solo dall'**ultima cella**. Con dim = 5: (4+1) % 5 = 0, mentre (3+1) % 5 = 4.
- **LIFO**, entrambe le operazioni dallo stesso lato, quello a costo O(1):
  - lista: insertFirst / removeFirst
  - array: `s[n++] = d` / `s[--n]`
- **FIFO**:
  - lista: insertLast / removeFirst
  - array circolare: head, tail e `% dim`

### 5. Memoria e stringhe
- `char s[10]` è allocato sullo stack; `new char[10]` sullo heap e va liberato con `delete[]`.
- Con `malloc` lo liberi con `free`.
- Lo spazio per `'\0'` va sempre contato.
- Gli elementi non inizializzati di un array o di una matrice locale hanno valore indeterminato.
- Con l'inizializzazione parziale `{...}`, gli elementi non indicati valgono 0.

### 6. Argomenti nuovi
- **Horner**: P(x) = a₀ + x(a₁ + x(a₂ + …)).
  - Costa O(n).
  - Il calcolo diretto costa O(n²) se xᵏ viene ricalcolato ogni volta.
- **rand**: vedi "cose minime da ricordare".

## Da riguardare più avanti

- **Sequenze S(n) senza (0,1,2)** (Esercitazione 13.1): ricorrenza S(n) = 3S(n−1) − S(n−3), ragionando sulla prima cifra (1 o 2 → S(n−1) ciascuna; 0 → S(n−1) − S(n−3), cioè tolte le `0 1 2 + resto`). Controllo: S(3) = 26, S(4) = 75.
