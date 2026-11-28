#include <stdio.h>

#define MAX 6

struct rozmiar {
    int wiersze;
    int kolumny;
};

void wczytaj_rozmiar(struct rozmiar *r){
    
    printf("Podaj jakiego rozmiaru chcesz macierz (maksymalnie 6x6)\n");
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

int main(void)
{
    long macierz[MAX][MAX];
    struct rozmiar r = {0, 0};    

    wczytaj_rozmiar(&r);
    wczytaj_macierz(macierz, &r);
    wyswietl_macierz(macierz, &r);   

    return 0;
}