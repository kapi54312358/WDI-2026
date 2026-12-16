#include <stdio.h>

#define MAX 12

int n, polowa, cel;
int wart[MAX + 1];
int wybrane[MAX];

int szukaj(int ile, int suma, int od)
{
    int i;

    if (ile == polowa) return suma == cel;
    if (suma > cel) return 0;

    for (i = od; i <= n - (polowa - ile) + 1; i++) {
        wybrane[ile] = i;
        if (szukaj(ile + 1, suma + wart[i], i + 1)) return 1;
    }
    return 0;
}

int main(void)
{
    int i, calosc = 0;

    printf("Podaj parzyste n od 2 do 12.\n");
    if (scanf("%d", &n) != 1 || n < 2 || n > MAX || n % 2 != 0) {
        printf("Podaj parzyste n od 2 do 12.\n");
        return 1;
    }
    printf("Podaj wartosci, musza one byc liczbami od 1 do 30.\n");
    for (i = 1; i <= n; i++) {
        if (scanf("%d", &wart[i]) != 1 || wart[i] < 1 || wart[i] > 30) {
            printf("Wartosci musza byc liczbami od 1 do 30.\n");
            return 1;
        }
        calosc += wart[i];
    }

    polowa = n / 2;
    cel = calosc / 2;

    wybrane[0] = 1;
    if (calosc % 2 == 0 && szukaj(1, wart[1], 2)) {
        for (i = 0; i < polowa; i++) printf(i ? " %d" : "%d", wybrane[i]);
        printf("\n");
    } else {
        printf("brak\n");
    }
    return 0;
}