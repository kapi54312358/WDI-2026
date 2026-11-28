#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROZMIAR 10

int main(void)
{
    int i=0, j=0, k=0, macierz[ROZMIAR][ROZMIAR][ROZMIAR];
    srand((unsigned)time(NULL));

    for(i=0; i<ROZMIAR; i++){
        for(j=0; j<ROZMIAR; j++){
            for(k=0; k<ROZMIAR; k++){
                macierz[i][j][k] = rand() % 10;
            }
        }
    }

    for(i=0; i<ROZMIAR; i++){
        printf("Warstwa %d\n", i+1);
        for(j=0; j<ROZMIAR; j++){
            for(k=0; k<ROZMIAR; k++){
                printf("| %d ", macierz[i][j][k]);
            }
            printf("|\n");
        }
        printf("\n");
    }
    return 0;
}