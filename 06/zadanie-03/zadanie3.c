#include <stdio.h>
#include <stdlib.h>

struct punkt {
        int x;
        int y;
};

int odleglosc (struct punkt p1, struct punkt p2){
    return abs(p1.x - p2.x) + abs(p1.y - p2.y);
}

int wczytaj(const char *a)
{
    int w;
    do {
        printf("%s = ", a);
        scanf("%d", &w);
    } while (w < -1000 || w > 1000);
    return w;
}

int main(void)
{
    struct punkt punkt1 = {0, 0}, punkt2 = {0, 0};

    printf("Podawaj wspolrzedne pierwszego punktu w zakresie [-1000, 1000]\n");
    punkt1.x = wczytaj("x");
    punkt1.y = wczytaj("y");

    printf("Podawaj wspolrzedne drugiego punktu w zakresie [-1000, 1000]\n");
    punkt2.x = wczytaj("x");
    punkt2.y = wczytaj("y");
    
    printf("odleglosc miejska pomiedzy punktami = %d\n", odleglosc(punkt1, punkt2));

    return 0;
}