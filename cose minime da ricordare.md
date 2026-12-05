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
