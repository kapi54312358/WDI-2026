#include <stdio.h>

#define ROZMIAR 4

int main(void)
{
    int i=0, j=0, macierz[ROZMIAR][ROZMIAR];

    printf("Uzupelnij tablice 4x4\n");
    for(i=0; i<ROZMIAR; i++){
        printf("%d rzad:\n", i+1);
        for(j=0; j<ROZMIAR; j++){
            scanf("%d", &macierz[i][j]);
        }
        printf("\n");
    }
    printf("\n");

    for(i=0; i<ROZMIAR; i++){
        for(j=0; j<ROZMIAR; j++){
            printf("%11d ", macierz[i][j]);
        }
        printf("\n");
    }

    return 0;
}