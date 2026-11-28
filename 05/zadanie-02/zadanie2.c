#include <stdio.h>
#include <stdlib.h>

short dlugosc_liczby (int a){
    int w=0;
    while(a != 0){
        w++;
        a /= 10;
    }
    return w;
}

void zamiana(char *liczba_s, int liczba_i){
    int i=0, dl=dlugosc_liczby(liczba_i), start=0;

    if(dl == 0){
        liczba_s[0] = '0';
        liczba_s[1] = '\0';
        return;
    }

    if(liczba_i < 0){
        liczba_s[0] = '-';
        start = 1; 
        dl++;
    }

    liczba_s[dl] = '\0';

    for(i=dl-1; i>=start; i--){
        liczba_s[i] = abs(liczba_i % 10) + '0';
        liczba_i /= 10;
    }
}

int main(void)
{
    int liczba_i=0;
    char liczba_s[12];

    printf("Podaj liczbe:\n");
    scanf("%d", &liczba_i);
    zamiana(liczba_s, liczba_i);
    printf("Liczba zapisana jako lancuch znakow: %s\n", liczba_s);

    return 0;
}