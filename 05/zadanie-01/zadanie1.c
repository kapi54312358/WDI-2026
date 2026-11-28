#include <stdio.h>

short dlugosc_liczby (int a){
    int w=0;
    while(a != 0){
        w++;
        a /= 10;
    }
    return w;
}

short porownaj (int liczba1, int liczba2){
    int i=0, dlugosc_l1=dlugosc_liczby(liczba1), dlugosc_l2=dlugosc_liczby(liczba2), dzielniki=1;

    if(dlugosc_l1 != dlugosc_l2) return 0;

    for (i = 1; i < dlugosc_l1; i++) dzielniki *= 10;

    for (i = dlugosc_l1; i > 0 ; i--)
    {
        if(liczba1 % 10 != (liczba2 / dzielniki) % 10)
            return 0;
        dzielniki /= 10;
        liczba1 /= 10;
    }

    return 1;
}

int main(void)
{
    int liczba1=0, liczba2=0;
    printf("Podaj dwie liczby: ");
    scanf("%d %d", &liczba1, &liczba2);
    
    if(porownaj(liczba1, liczba2))
        printf("podane liczby sa lustrzane\n");
    else
        printf("podane liczby nie sa lustrzane\n");

    return 0;
}