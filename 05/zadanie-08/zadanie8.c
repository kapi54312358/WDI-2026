#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 3          /* rozmiar kazdego wymiaru */
#define WYMIARY 5    /* liczba wymiarow tablicy */

const char *nazwy[WYMIARY] = {"ZBIOR", "ZESTAW", "KOSTKA", "WARSTWA", "WIERSZ"};

/* Wczytuje jedna liczbe z linii. Zwraca 1 gdy sie udalo, 0 gdy nie. */
int wczytaj_liczbe(int *x)
{
    char bufor[100];
    char smiec;

    if(fgets(bufor, sizeof bufor, stdin) == NULL) return 0;
    /* %c sprawdza, czy po liczbie nie ma zadnych innych znakow */
    return sscanf(bufor, "%d %c", x, &smiec) == 1;
}

/* Pyta tak dlugo, az uzytkownik poda liczbe z zakresu min..max */
int wczytaj_zakres(const char *komunikat, int min, int max)
{
    int x = 0;

    while(1){
        printf("%s (%d-%d): ", komunikat, min, max);
        if(wczytaj_liczbe(&x) && x >= min && x <= max) return x;
        if(feof(stdin)) exit(0);
        printf("Niepoprawna wartosc.\n");
    }
}

/*
 * Wyznacza zakres petli dla kazdego wymiaru:
 * wymiar ustalony przez uzytkownika -> tylko jeden indeks,
 * wymiar wolny -> od 0 do N-1.
 */
void ustaw_zakres(int poziom, int idx[], int od[], int do_[])
{
    int d;

    for(d = 0; d < WYMIARY; d++){
        if(d < poziom - 1){
            od[d] = idx[d];
            do_[d] = idx[d];
        }
        else{
            od[d] = 0;
            do_[d] = N - 1;
        }
    }
}

/* Przechodzi po wybranym fragmencie: wyswietla go (edycja = 0) albo wczytuje nowe wartosci (edycja = 1) */
void przejdz(int t[][N][N][N][N], int od[], int do_[], int edycja)
{
    int a, b, c, d, e;

    for(a = od[0]; a <= do_[0]; a++){
        for(b = od[1]; b <= do_[1]; b++){
            for(c = od[2]; c <= do_[2]; c++){
                printf("Zestaw %d, Kostka %d, Warstwa %d:\n", a + 1, b + 1, c + 1);

                for(d = od[3]; d <= do_[3]; d++){
                    for(e = od[4]; e <= do_[4]; e++){
                        if(edycja){
                            printf("  wiersz %d, element %d = ", d + 1, e + 1);
                            while(!wczytaj_liczbe(&t[a][b][c][d][e])){
                                if(feof(stdin)) exit(0);
                                printf("  Podaj liczbe calkowita: ");
                            }
                        }
                        else{
                            printf("| %3d ", t[a][b][c][d][e]);
                        }
                    }
                    if(!edycja) printf("|\n");
                }
                printf("\n");
            }
        }
    }
}

/* Wypisuje, jaki fragment jest obecnie wybrany, np. "KOSTKA (ZESTAW 1, KOSTKA 2)" */
void opisz_wybor(int poziom, int idx[])
{
    int d;

    printf("%s", nazwy[poziom - 1]);
    if(poziom > 1){
        printf(" (");
        for(d = 0; d < poziom - 1; d++){
            if(d > 0) printf(", ");
            printf("%s %d", nazwy[d + 1], idx[d] + 1);
        }
        printf(")");
    }
}

int main(void)
{
    int tablica[N][N][N][N][N];
    int idx[WYMIARY - 1] = {0, 0, 0, 0};   /* numery wybranego zestawu, kostki, warstwy, wiersza */
    int od[WYMIARY], do_[WYMIARY];
    int poziom = 1, opcja = 0;
    int a, b, c, d, e;
    char komunikat[50];

    srand((unsigned)time(NULL));

    /* wypelnienie tablicy losowymi cyframi 0-9 */
    for(a = 0; a < N; a++)
        for(b = 0; b < N; b++)
            for(c = 0; c < N; c++)
                for(d = 0; d < N; d++)
                    for(e = 0; e < N; e++)
                        tablica[a][b][c][d][e] = rand() % 10;

    while(1){
        printf("\nWybrany fragment: ");
        opisz_wybor(poziom, idx);
        printf("\n");
        printf("0 - Zakoncz program\n");
        printf("1 - Wybierz poziom\n");
        printf("2 - Wyswietl wartosci\n");
        printf("3 - Zmien wartosci\n");

        opcja = wczytaj_zakres("Opcja", 0, 3);
        printf("\n");

        switch(opcja)
        {
        case 0:
            return 0;

        case 1:
            for(d = 0; d < WYMIARY; d++)
                printf("%d - %s\n", d + 1, nazwy[d]);
            poziom = wczytaj_zakres("Poziom", 1, WYMIARY);

            /* poziom n wymaga podania n-1 numerow */
            for(d = 0; d < poziom - 1; d++){
                sprintf(komunikat, "Numer: %s", nazwy[d + 1]);
                idx[d] = wczytaj_zakres(komunikat, 1, N) - 1;
            }
            break;

        case 2:
            ustaw_zakres(poziom, idx, od, do_);
            przejdz(tablica, od, do_, 0);
            break;

        case 3:
            ustaw_zakres(poziom, idx, od, do_);
            przejdz(tablica, od, do_, 1);
            break;
        }
    }
}