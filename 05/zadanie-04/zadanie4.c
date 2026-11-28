#include <stdio.h>
#include <ctype.h>

void zlicz(char *napis, int *a){
    int i=0, litera=0;
    while(napis[i] != '\0'){
        litera=tolower((unsigned char)napis[i]);
        if(litera >= 'a' && litera <='z')
            a[litera-'a']++;
        i++;
    }
}

int main(void)
{
    int i=0, alfabet[26];
    char slowo[21];
    
    for(i=0; i<26; i++)  alfabet[i]=0;
    
    printf("Podaj slowo:\n");
    scanf("%20s",slowo);
    
    zlicz(slowo, alfabet);

    printf("Liczba samoglosek:\n");
    printf("a - %d\n", alfabet['a'-'a']);
    printf("e - %d\n", alfabet['e'-'a']);
    printf("i - %d\n", alfabet['i'-'a']);
    printf("o - %d\n", alfabet['o'-'a']);
    printf("u - %d\n", alfabet['u'-'a']);
    printf("y - %d\n", alfabet['y'-'a']);
    
    return 0;
}