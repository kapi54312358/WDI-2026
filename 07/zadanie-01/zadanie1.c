#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int losuj(void)
{
    return 1 + rand()%100;
}

int main(void)
{
    int liczba=0, proba=-1, liczba_prob=0;

    srand((unsigned)time(NULL));
    liczba = losuj();

    printf("Zgadnij liczbe:\n");
    while(proba != liczba){
        scanf("%d", &proba);
        if(proba >= 1 && proba <= 100)
            liczba_prob++;
        else{
            printf("Zgaduj liczby w zakresie 1-100\n");
            continue;
        }
        if(liczba == proba)
            printf("trafiles, liczba prob: %d\n", liczba_prob);
        if(liczba > proba)
            printf("wieksza\n");
        if(liczba < proba)
            printf("mniejsza\n");
    }

    return 0;
}