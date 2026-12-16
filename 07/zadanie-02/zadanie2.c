#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int losuj(void)
{
    return rand()%10000;
}

int liczba_x(int liczba, int proba){
    int i=0, w=0;
    for(i=0; i<4; i++){
        if(liczba % 10 == proba % 10) w++;
        liczba /= 10;
        proba /= 10;
    }
    return w;
}

int liczba_y(int kod, int proba)
{
    int i, wspolne = 0, x = liczba_x(kod, proba);
    int ile_kod[10] = {0}, ile_proba[10] = {0};

    for (i = 0; i < 4; i++) {
        ile_kod[kod % 10]++;
        ile_proba[proba % 10]++;
        kod /= 10;
        proba /= 10;
    }
    for (i = 0; i < 10; i++)
        wspolne += (ile_kod[i] < ile_proba[i]) ? ile_kod[i] : ile_proba[i];

    return wspolne - x;
}

int main(void)
{
    int liczba=0, proba=-1, liczba_prob=1;

    srand((unsigned)time(NULL));
    liczba = losuj();

    printf("Zgaduj kod 4 cyfrowy:\n");
    while (scanf("%d", &proba) == 1){
        printf("%d | %d\n", liczba_x(liczba, proba), liczba_y(liczba, proba));
        if (proba == liczba) {
            printf("Gratulacje, wygrales, liczba prob: %d\n", liczba_prob);
            return 0;
        }
        liczba_prob++;
    }
    
    return 0;
}