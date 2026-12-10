#include <stdio.h>

#define MAX 6

struct rozmiar {
    int wiersze;
    int kolumny;
};

void wczytaj_rozmiar(struct rozmiar *r){
    
    printf("Podaj jakiego rozmiaru chcesz macierz (maksymalnie 6 6)\n");
    scanf("%d %d", &r->wiersze, &r->kolumny);

    while(r->wiersze < 1 || r->wiersze > MAX || r->kolumny < 1 || r->kolumny > MAX){
        printf("Nie moge wczytac takiego rozmiaru\n");
        printf("Podaj jakiego rozmiaru chcesz macierz (MAKSYMALNIE 6x6)\n");
        scanf("%d %d", &r->wiersze, &r->kolumny);
    }
}

void wczytaj_macierz(long macierz[][MAX], struct rozmiar *r){
    int i=0, j=0;   

    printf("Uzupelnij tablice %dx%d\n", r->wiersze, r->kolumny);
    for(i=0; i<r->wiersze; i++){
        printf("%d rzad:\n", i+1);
        for(j=0; j<r->kolumny; j++){
            scanf("%ld", &macierz[i][j]);
        }
        printf("\n");
    }
}

void wyswietl_macierz(long macierz[][MAX], struct rozmiar *r){
    int i=0, j=0;

    for(i=0; i<r->wiersze; i++){
        for(j=0; j<r->kolumny; j++){
            printf("%ld\t", macierz[i][j]);
        }
        printf("\n");
    }
}

int mnozenie_macierzy(long a[][MAX], long b[][MAX], long w[][MAX], struct rozmiar *ra, struct rozmiar *rb, struct rozmiar *rw)
{
    int i=0, j=0, k=0;

    if(ra->wiersze == 0 || rb->wiersze == 0) return -1;
    if(ra->kolumny != rb->wiersze) return -1;

    rw->wiersze = ra->wiersze;
    rw->kolumny = rb->kolumny;

    for(i = 0; i < rw->wiersze; i++){
        for(j = 0; j < rw->kolumny; j++){
            w[i][j] = 0;
            for(k = 0; k < ra->kolumny; k++)
                w[i][j] += a[i][k] * b[k][j];
        }
    }
    return 0;
}

int main(void)
{
    long macierz1[MAX][MAX], macierz2[MAX][MAX], macierzw[MAX][MAX];
    struct rozmiar r1 = {0, 0}, r2 = {0, 0}, r3 = {0, 0};    
    int opcja=3, wynik=1;

    while(1){
        printf("Kalkulator mnozenia macierzy, wybierz opcje:\n");
        printf("0 - zamknij\n");
        printf("1 - zmien macierz 1\n");
        printf("2 - zmien macierz 2\n");
        printf("3 - wyswietl mnozenie\n");
        scanf("%d", &opcja);

        switch (opcja)
        {
        case 0:
            return 0;
            break;

        case 1:
            wczytaj_rozmiar(&r1);
            wczytaj_macierz(macierz1, &r1);
            break;

        case 2:
            wczytaj_rozmiar(&r2);
            wczytaj_macierz(macierz2, &r2);
            break;

        case 3:
            wynik = mnozenie_macierzy(macierz1, macierz2, macierzw, &r1, &r2, &r3);
            if(wynik == 0) wyswietl_macierz(macierzw, &r3);
            else printf("Mnozenie tych macierzy nie jest mozliwe\n");
            break;

        default:
            break;
        }
    }    

    return 0;
}