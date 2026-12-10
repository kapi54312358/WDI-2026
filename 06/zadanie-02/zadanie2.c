#include <stdio.h>

#define N 3

void wczytaj_macierz(long macierz[N][N]){
    int i=0, j=0;   

    printf("Uzupelnij tablice %dx%d\n", N, N);
    for(i=0; i<N; i++){
        printf("%d rzad:\n", i+1);
        for(j=0; j<N; j++){
            scanf("%ld", &macierz[i][j]);
        }
        printf("\n");
    }
}

void transponuj_macierz(long macierz1[N][N], long macierzw[N][N]){
    int i=0, j=0;
    for(i=0; i<N; i++){
        for(j=0; j<N; j++){
            macierzw[j][i] = macierz1[i][j];
        }
    }    
}

void wyswietl_macierz(long macierz[N][N]){
    int i=0, j=0;

    for(i=0; i<N; i++){
        for(j=0; j<N; j++){
            printf("%ld\t", macierz[i][j]);
        }
        printf("\n");
    }
}

int main(void)
{
    long macierz1[N][N], macierzw[N][N];

    wczytaj_macierz(macierz1);
    transponuj_macierz(macierz1, macierzw);
    wyswietl_macierz(macierzw);

    return 0;
}