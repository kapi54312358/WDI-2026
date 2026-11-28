#include <stdio.h>

#define ROZMIAR 4

void sortuj_macierz(int A[][ROZMIAR], int n)
{
    int i=0, j=0, k=0, temp=0;

    for(i=0; i<n; i++)
    {
        for(j=0; j<n-1; j++)
        {
            for(k=0; k<n-1-j; k++){
                if(A[i][k] > A[i][k+1])
                {
                    temp = A[i][k];
                    A[i][k] = A[i][k+1];
                    A[i][k+1] = temp;
                }
            }
        }
    }
}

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

    sortuj_macierz(macierz, ROZMIAR);

    for(i=0; i<ROZMIAR; i++){
        for(j=0; j<ROZMIAR; j++){
            printf("%11d ", macierz[i][j]);
        }
        printf("\n");
    }

    return 0;
}