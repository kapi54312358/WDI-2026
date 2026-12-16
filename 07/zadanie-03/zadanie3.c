#include <stdio.h>

#define N 4

void wypisz_szalke(const char *nazwa, const int odw[], const int poz[], int strona)
{
    int i, pierwszy = 1;

    printf("%s: ", nazwa);
    for (i = 0; i < N; i++) {
        if (poz[i] == strona) {
            if (!pierwszy) printf(", ");
            printf("%d", odw[i]);
            pierwszy = 0;
        }
    }
    if (pierwszy) printf("brak");
    printf("\n");
}

int main(void)
{
    int poz[N], najlepsze[N], odw[N] = {1, 3, 9, 27};
    int masa, kombinacja, k, i, roznica, uzyte, najmniej = N + 1;

    printf("Podaj liczbe w zakresie 1-40\n");
    if (scanf("%d", &masa) != 1 || masa < 1 || masa > 40) {
        printf("Podaj liczbe calkowita od 1 do 40.\n");
        return 1;
    }

    for (kombinacja = 0; kombinacja < 81; kombinacja++) {
        k = kombinacja;
        roznica = 0;
        uzyte = 0;
        for (i = 0; i < N; i++) {
            poz[i] = k % 3 - 1;
            k /= 3;
            roznica += poz[i] * odw[i];
            if (poz[i] != 0) uzyte++;
        }

        if (roznica == masa && uzyte < najmniej) {
            najmniej = uzyte;
            for (i = 0; i < N; i++) najlepsze[i] = poz[i];
        }
    }

    if (najmniej > N) {
        printf("brak\n");
        return 0;
    }

    wypisz_szalke("Lewa", odw, najlepsze, -1);
    wypisz_szalke("Prawa", odw, najlepsze, 1);
    printf("Liczba odwaznikow: %d\n", najmniej);

    return 0;
}