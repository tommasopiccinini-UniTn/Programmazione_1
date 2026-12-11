# Complessità computazionale — Programmazione 1

Appunti per la seconda prova teorica, limitati agli argomenti di complessità individuati nel [piano di studio](../../Piano_Studio_Provetta2/README.md) e ai collegamenti verificabili nella lezione 8.1 sulla ricorsione. Le spiegazioni e gli esempi svolti sono rielaborazioni didattiche, non trascrizioni delle slide. Il contenuto integrale dei PDF 11.1, 11.3, 13.1 ed E23 non è stato verificato direttamente: il piano di studio è la fonte indiretta per questi argomenti.

## 1. Che cosa si misura

La complessità temporale descrive come cresce il costo di un algoritmo al crescere della dimensione del problema. Non misura direttamente i secondi di esecuzione: si considera il numero di operazioni elementari secondo un modello di costo.

| Simbolo | Significato |
|---|---|
| $N$ | Dimensione del problema, per esempio numero di elementi dell'array |
| $T(N)$ | Funzione di costo temporale |
| $f(N)$ | Funzione usata per descrivere la crescita |
| $c,c_1,c_2$ | Costanti positive indipendenti da N |
| $n_0$ | Soglia a partire dalla quale vale una disuguaglianza |
| $\forall$ | Per ogni |
| $\exists$ | Esiste |
| $\in$ | Appartiene |
| $\log_2 N$ | Logaritmo in base 2 |
| $\sum$ | Sommatoria |

Per esempio, $T(N)=3N+5$ descrive tre operazioni per elemento e cinque operazioni indipendenti da N. Per N grande il comportamento è lineare.

## 2. Notazioni asintotiche

### O grande: limite superiore

$T(N)\in O(f(N))$ se esistono $c>0$ e $n_0$ tali che, per ogni $N\ge n_0$:

$$0\le T(N)\le c f(N).$$

Significa che T non cresce più velocemente di f, a meno di un fattore costante.

Esempio: $T(N)=3N+5$. Scegliendo $c=4$, $n_0=5$:

$$3N+5\le4N\iff N\ge5.$$

Quindi $T(N)\in O(N)$.

### Omega grande: limite inferiore

$T(N)\in\Omega(f(N))$ se esistono $c>0$ e $n_0$ tali che, per ogni $N\ge n_0$:

$$0\le c f(N)\le T(N).$$

Significa che T cresce almeno quanto f, a meno di un fattore costante.

Per $T(N)=3N+5$, scegliendo $c=3$ e $n_0=1$, si ha $3N\le3N+5$. Quindi $T(N)\in\Omega(N)$.

### Theta grande: limite stretto

$T(N)\in\Theta(f(N))$ se esistono $c_1,c_2>0$ e $n_0$ tali che, per ogni $N\ge n_0$:

$$0\le c_1 f(N)\le T(N)\le c_2 f(N).$$

T e f crescono allo stesso ordine. Nell'esempio:

$$3N\le3N+5\le4N\quad(N\ge5).$$

Dunque $T(N)\in\Theta(N)$.

| Notazione | Significato |
|---|---|
| O | Cresce al massimo quanto |
| Ω | Cresce almeno quanto |
| Θ | Cresce allo stesso ordine |

Una funzione lineare è anche O(N²): è un limite superiore valido ma meno preciso. Non è invece Θ(N²).

## 3. Ordine di crescita

Per un polinomio di costo si conserva il termine dominante e si elimina il suo coefficiente costante.

Esempio: $5N^3+8N^2+20N+100\in\Theta(N^3)$.

Ordine crescente asintotico:

$$1,\quad\log N,\quad N,\quad N\log N,\quad N^2,\quad N^3,\quad 2^N.$$

| Costo | Classe |
|---|---|
| 25 | Θ(1), costante |
| 3N+100 | Θ(N), lineare |
| N²+7N+9 | Θ(N²), quadratica |
| 4 log₂ N+8 | Θ(log N), logaritmica |
| N log N+3N | Θ(N log N) |
| 2ᴺ+N³ | Θ(2ᴺ), esponenziale |

## 4. Analisi di codice iterativo

Si assumono assegnazioni, confronti, operazioni aritmetiche semplici e accessi a un elemento di array a costo costante. Gli esempi seguenti servono a spiegare gli argomenti indicati nel piano di studio.

### Costo costante

```c
for (int i = 0; i < 100; i++)
    x++;
```

100 iterazioni indipendenti da N: Θ(1).

### Costo lineare

```c
for (int i = 0; i < n; i++)
    x++;
```

Inizializzazione: 1; controllo: N+1; incremento: N; corpo: N. Se ognuna di queste voci costa una unità, T(N)=3N+2, quindi Θ(N).

Due cicli consecutivi di N iterazioni ciascuno hanno costo 2N, quindi Θ(N), non Θ(N²).

### Cicli annidati

```c
for (int i = 0; i < n; i++)
    for (int j = 0; j < n; j++)
        x++;
```

Per ogni iterazione esterna si eseguono N iterazioni interne. Il corpo è eseguito N² volte: Θ(N²).

Se il limite interno dipende da i, bisogna sommare le iterazioni effettive:

```c
for (int i = 0; i < n; i++)
    for (int j = 0; j < i; j++)
        x++;
```

Per N=5 si hanno 0+1+2+3+4=10 esecuzioni. In generale:

$$\sum_{i=0}^{N-1} i=\frac{N(N-1)}2\in\Theta(N^2).$$

Questo è un esempio esplicativo dei cicli annidati, non una tipologia di domanda di cui sia stata verificata separatamente la frequenza.

### Costo logaritmico

```c
while (n > 1)
    n = n / 2;
```

Per N=16: 16 → 8 → 4 → 2 → 1, quattro iterazioni. Se N è una potenza di 2, dopo k dimezzamenti N/2^k=1, quindi k=log₂ N. Complessità Θ(log N).

Un ciclo esterno lineare e uno interno logaritmico indipendente hanno costo Θ(N log N).

## 5. Caso migliore e peggiore

```c
int cerca(int a[], int n, int x) {
    for (int i = 0; i < n; i++)
        if (a[i] == x)
            return i;
    return -1;
}
```

Contando i confronti con x:

- Caso migliore: x è il primo elemento, T_best(N)=1.
- Caso peggiore: x è l'ultimo o è assente, T_worst(N)=N.

**Non confondere il caso analizzato con il simbolo asintotico.** O è un limite superiore, Ω un limite inferiore, Θ un limite stretto. Si possono applicare tutti e tre a ciascuna funzione di costo.

| Caso | O | Ω | Θ |
|---|---|---|---|
| Migliore | O(1) | Ω(1) | Θ(1) |
| Peggiore | O(N) | Ω(N) | Θ(N) |

Si usa spesso O per il caso peggiore perché interessa un limite superiore al costo nel caso più sfavorevole; non è la definizione di O.

## 6. Ricorsione ed equazioni di ricorrenza

La ricorsione risolve un problema mediante sottoproblemi più piccoli. La lezione 8.1 (slide 37 e 45–56) distingue il caso base, risolto direttamente, dal caso induttivo, che usa le soluzioni di istanze più piccole.

Una ricorrenza esprime il costo T(N) attraverso il costo delle chiamate ricorsive e il lavoro svolto localmente.

```c
int f(int n) {
    if (n <= 1) return 1;
    return 2 * f(n / 2);
}
```

C'è una sola chiamata su N/2, più lavoro costante: T(N)=T(N/2)+c. Il 2 davanti al risultato della chiamata è una moltiplicazione, non una seconda chiamata.

Per gli esempi seguenti si assume N potenza di 2 e T(1)=1.

### 6.1 T(N)=T(N/2)+2

Schema riportato nel piano di studio per la seconda prova del 19/12/2025.

```text
T(16)   costo locale 2
  |
T(8)    costo locale 2
  |
T(4)    costo locale 2
  |
T(2)    costo locale 2
  |
T(1)    costo base   1
```

Espansione:

$$T(N)=T(N/2)+2=T(N/4)+4=T(N/8)+6.$$

Dopo k espansioni:

$$T(N)=T(N/2^k)+2k.$$

Il caso base si raggiunge per N/2^k=1, dunque k=log₂ N.

$$T(N)=1+2\log_2N\in\Theta(\log N).$$

### 6.2 T(N)=T(N/2)+N

Una chiamata per livello, ma il costo locale è proporzionale alla dimensione corrente.

```text
T(16)   costo 16
  |
T(8)    costo 8
  |
T(4)    costo 4
  |
T(2)    costo 2
  |
T(1)    costo 1
```

$$T(N)=N+N/2+N/4+\dots+1=2N-1.$$

Quindi Θ(N), non Θ(log N). Il numero dei livelli da solo non determina il costo.

### 6.3 T(N)=2T(N/2)+N

Schema tipico del Merge Sort: due sottoproblemi di metà dimensione e lavoro lineare per combinarli.

```text
               8                costo livello: 8
             /   \
            4     4             costo livello: 8
           / \   / \
          2   2 2   2           costo livello: 8
         /\  /\ /\  /\
         1 1 1 1 1 1 1 1        costo livello: 8
```

| Livello k | Nodi | Costo per nodo | Totale |
|---|---|---|---|
| 0 | 1 | N | N |
| 1 | 2 | N/2 | N |
| 2 | 4 | N/4 | N |
| k | 2^k | N/2^k | N |

Il costo per livello è N. I livelli sono log₂ N+1 includendo le foglie.

$$T(N)=N(\log_2 N+1)\in\Theta(N\log N).$$

### 6.4 Ricorsione su N-1: potenza e Torri di Hanoi

Una funzione per la potenza con una chiamata su n-1 (esponente non negativo):

```c
int pot(int m, int n) {
    if (n == 0) return 1;
    return m * pot(m, n - 1);
}
```

T(N)=T(N-1)+c, con N esponente: Θ(N), assumendo costo costante delle operazioni.

Nelle Torri di Hanoi, trattate nella lezione 8.1, slide 45–54, il problema di N dischi richiede due sottoproblemi da N-1 dischi e una mossa aggiuntiva. Contando le mosse:

$$T(1)=1,\qquad T(N)=2T(N-1)+1.$$

Per N=1,2,3,4 si ottengono rispettivamente 1,3,7,15 mosse. In generale T(N)=2^N-1, quindi Θ(2^N).

La lezione 8.1 richiama inoltre l'impatto delle chiamate ricorsive sui tempi e sull'occupazione dello stack: una chiamata dispone di un proprio ambiente di esecuzione, che viene rimosso quando termina.

## 7. Ricerca e ordinamento

Il piano di studio individua ricerca sequenziale, ricerca binaria e ordinamenti come argomenti pertinenti. La tabella riassume i costi delle implementazioni standard, non pretende di riprodurre le singole implementazioni del professore.

| Algoritmo | Migliore | Peggiore |
|---|---|---|
| Ricerca sequenziale | Θ(1) | Θ(N) |
| Ricerca binaria | Θ(1) | Θ(log N) |
| Insertion Sort | Θ(N) | Θ(N²) |
| Selection Sort | Θ(N²) | Θ(N²) |
| Bubble Sort con arresto anticipato | Θ(N) | Θ(N²) |
| Merge Sort standard | Θ(N log N) | Θ(N log N) |
| Ricerca in lista | Θ(1) | Θ(N) |
| Ricerca in ABR | Θ(1) | Θ(N) |
| Visita completa di un albero | Θ(N) | Θ(N) |

La ricerca binaria richiede dati ordinati: confronta con l'elemento centrale e dimezza l'intervallo. Insertion Sort inserisce ogni elemento nella parte già ordinata; nel caso peggiore deve attraversarla, producendo un costo quadratico. Merge Sort divide in due, ordina ricorsivamente e fonde le metà in tempo lineare.

Per gli alberi binari di ricerca il costo di una ricerca dipende dall'altezza: al massimo h+1 nodi visitati. Un albero bilanciato ha altezza Θ(log N); un albero degenerato può avere altezza N-1. Non è quindi corretto attribuire indistintamente costo logaritmico a tutti gli ABR.

## 8. Metodo di risoluzione

1. Identificare N.
2. Specificare, quando necessario, il caso migliore o peggiore.
3. Contare le operazioni o le iterazioni effettive.
4. Per le funzioni ricorsive, distinguere numero di chiamate, dimensione dei sottoproblemi e costo locale.
5. Individuare il caso base e il numero di livelli.
6. Sommare i costi di tutti i livelli.
7. Indicare il limite asintotico richiesto, motivandolo.

## Fonti e priorità

- [Piano di studio seconda provetta](../../Piano_Studio_Provetta2/README.md): complessità riportata in 38/62 prove complessive, 15/22 recenti, 2/2 seconde provette. Sono frequenze riferite dal piano, non ricalcolate.
- [8.1 Programmazione ricorsiva](../../Lezioni/8.1%20ProgrammazioneRicorsiva.pdf): caso base e induttivo, Torri di Hanoi, chiamate e stack.
- [11.1 Ricerca](../../Lezioni/11.1%20Ricerca.pdf), [11.3 Ordinamento](../../Lezioni/11.3%20Ordinamento.pdf), [12.1 Alberi binari](../../Lezioni/12.1%20AlberiBinariRIcerca.pdf), [13.1 Esercizi complessità ABR](../../Esercitazioni/13.1%20Esercizi-ComplessitaABR.pdf), [E23 Ripasso seconda provetta](../../Esercitazioni/E23%20EsameTeoricoProvetta2.pdf): riferimenti individuati nel repository e nel piano, non verificati integralmente.

Sono esclusi gli approfondimenti non confermati dal materiale consultato: metodo dei limiti, o piccolo, omega piccolo, proprietà formali di transitività/simmetria/dualità, dimostrazione del cambio di base, tabella generale delle sommatorie e analisi asintotica separata dello spazio. Nessun quiz o esercizio di verifica.
