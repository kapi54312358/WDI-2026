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

short warunekI(char *liczba_s, int liczba_i){
    int i=0, suma=0, dl=dlugosc_liczby(liczba_i), start=0, pom=1;

    if(liczba_i < 0){
        start++;
        dl++;
        pom *= -1;
    }

    for(i=dl-1; i>=start; i--) suma += liczba_s[i] - '0';

    return pom * suma == liczba_i;
}

short warunekII(char *liczba_s, int liczba_i){
    int i=0, iloczyn=1, dl=dlugosc_liczby(liczba_i), start=0;
    
    if(liczba_i == 0)   return 1;

    if(liczba_i < 0){
        start++;
        dl++;
        iloczyn *= -1;
    }

    for(i=dl-1; i>=start; i--) iloczyn *= liczba_s[i] - '0';

    return iloczyn == liczba_i;
}

int main(void)
{
    int liczba_i=0;
    char liczba_s[12];

    printf("Podaj liczbe:\n");
    scanf("%d", &liczba_i);

    zamiana(liczba_s, liczba_i);
    
    /*dla liczb ujemnych sprawdza czy -x == -(suma cyfr x)*/
    if(warunekI(liczba_s, liczba_i))    printf("I warunek zostal spelniony\n");
    else    printf("I warunek nie zostal spelniony\n");
    if(warunekII(liczba_s, liczba_i))    printf("II warunek zostal spelniony\n");
    else    printf("II warunek nie zostal spelniony\n");

    return 0;
}