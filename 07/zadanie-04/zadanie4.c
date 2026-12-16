#include <stdio.h>

#define MAX 30

int rozgrywka(int n, int k, int odpadaja[])
{
    int krag[MAX];
    int ile = n, pos = 0, idx, i, j = 0;

    for (i = 0; i < n; i++) krag[i] = i + 1;

    while (ile > 1) {
        idx = (pos + k - 1) % ile;
        odpadaja[j++] = krag[idx];

        for (i = idx; i < ile - 1; i++) krag[i] = krag[i + 1];
        ile--;

        pos = idx % ile;
    }
    return krag[0];
}

int main(void)
{
    int n, cel, k, i;
    int odpadaja[MAX];

    printf("Podaj liczby n-liczba graczy (2-30) oraz cel osoby ktora ma zostac (1-n)\n");
    if (scanf("%d %d", &n, &cel) != 2 || n < 2 || n > MAX || cel < 1 || cel > n) {
        printf("Podaj n od 2 do 30 oraz cel od 1 do n.\n");
        return 1;
    }

    for (k = 1; k <= n; k++) {
        if (rozgrywka(n, k, odpadaja) == cel) {
            printf("Krok: %d\n", k);
            printf("Odpadaja:");
            for (i = 0; i < n - 1; i++) printf(" %d", odpadaja[i]);
            printf("\nPozostaje: %d\n", cel);
            return 0;
        }
    }

    printf("brak\n");
    return 0;
}