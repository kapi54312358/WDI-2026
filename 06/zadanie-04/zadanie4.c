#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PILKARZY 20
#define MAX_DRUZYN 4
#define MAX_MECZOW 6
#define MAX_W_DRUZYNIE 5

enum kategoria { TRAMPKARZ, JUNIOR, SENIOR };
enum stan { ZAPLANOWANY, ROZEGRANY, ODWOLANY };
enum rezultat { WYGRANA, PRZEGRANA, REMIS };

const char *nazwy_kategorii[] = {"TRAMPKARZ", "JUNIOR", "SENIOR"};
const char *nazwy_rezultatow[] = {"WYGRANA", "PRZEGRANA", "REMIS"};

struct pilkarz {
        char imie[20];
        char nazwisko[30];
        int wiek;
        enum kategoria kat;
        int druzyna;
        int aktywny;
};

struct druzyna {
        char nazwa[30];
        enum kategoria kat;
        int pilkarze[MAX_W_DRUZYNIE];
        int liczba;
};

struct mecz {
        int druzyna1;
        int druzyna2;
        enum stan stan;
        union {
                struct {
                        int gole1;
                        int gole2;
                } wynik;
                char powod[50];
        } dane;
};

struct liga {
        enum kategoria kat;
        int druzyny[MAX_DRUZYN];
        int liczba_druzyn;
        struct mecz mecze[MAX_MECZOW];
        int liczba_meczow;
        int utworzona;
};

int wczytaj(const char *a, int min, int max)
{
    int w;
    do {
        printf("%s: ", a);
        scanf("%d", &w);
    } while (w < min || w > max);
    return w;
}

enum kategoria kategoria_z_wieku(int wiek)
{
    if (wiek <= 14)
        return TRAMPKARZ;
    if (wiek <= 18)
        return JUNIOR;
    return SENIOR;
}

int wypisz_pilkarzy(struct pilkarz p[], struct druzyna d[])
{
    int i, n = 0;

    for (i = 0; i < MAX_PILKARZY; i++) {
        if (p[i].aktywny) {
            printf("%d. %s %s, %d lat, %s, ", i + 1, p[i].imie, p[i].nazwisko,
                   p[i].wiek, nazwy_kategorii[p[i].kat]);
            if (p[i].druzyna == -1)
                printf("bez druzyny\n");
            else
                printf("druzyna: %s\n", d[p[i].druzyna].nazwa);
            n++;
        }
    }
    if (n == 0)
        printf("Brak pilkarzy\n");
    return n;
}

int wybierz_pilkarza(struct pilkarz p[], struct druzyna d[])
{
    int i;

    if (wypisz_pilkarzy(p, d) == 0)
        return -1;
    i = wczytaj("Numer pilkarza", 1, MAX_PILKARZY) - 1;
    if (!p[i].aktywny) {
        printf("Nie ma takiego pilkarza\n");
        return -1;
    }
    return i;
}

void dodaj_pilkarza(struct pilkarz p[])
{
    int i = 0;

    while (i < MAX_PILKARZY && p[i].aktywny)
        i++;
    if (i == MAX_PILKARZY) {
        printf("Osiagnieto limit %d pilkarzy\n", MAX_PILKARZY);
        return;
    }

    printf("Imie: ");
    scanf("%19s", p[i].imie);
    printf("Nazwisko: ");
    scanf("%29s", p[i].nazwisko);
    p[i].wiek = wczytaj("Wiek", 10, 99);
    p[i].kat = kategoria_z_wieku(p[i].wiek);
    p[i].druzyna = -1;
    p[i].aktywny = 1;
    printf("Dodano pilkarza nr %d, kategoria %s\n", i + 1, nazwy_kategorii[p[i].kat]);
}

void edytuj_pilkarza(struct pilkarz p[], struct druzyna d[])
{
    int i, wiek;

    i = wybierz_pilkarza(p, d);
    if (i < 0)
        return;

    printf("Nowe imie: ");
    scanf("%19s", p[i].imie);
    printf("Nowe nazwisko: ");
    scanf("%29s", p[i].nazwisko);
    wiek = wczytaj("Nowy wiek", 10, 99);
    if (p[i].druzyna != -1 && kategoria_z_wieku(wiek) != p[i].kat) {
        printf("Nowy wiek nie pasuje do kategorii druzyny, wiek bez zmian\n");
        return;
    }
    p[i].wiek = wiek;
    p[i].kat = kategoria_z_wieku(wiek);
    printf("Zapisano zmiany\n");
}

void usun_pilkarza(struct pilkarz p[], struct druzyna d[])
{
    int i;

    i = wybierz_pilkarza(p, d);
    if (i < 0)
        return;
    if (p[i].druzyna != -1) {
        printf("Najpierw usun pilkarza z druzyny %s\n", d[p[i].druzyna].nazwa);
        return;
    }
    p[i].aktywny = 0;
    printf("Usunieto pilkarza\n");
}

void wypisz_druzyny(struct pilkarz p[], struct druzyna d[], int ld)
{
    int i, j, k;

    if (ld == 0)
        printf("Brak druzyn\n");
    for (i = 0; i < ld; i++) {
        printf("%d. %s, %s, pilkarze %d/%d\n", i + 1, d[i].nazwa,
               nazwy_kategorii[d[i].kat], d[i].liczba, MAX_W_DRUZYNIE);
        for (j = 0; j < d[i].liczba; j++) {
            k = d[i].pilkarze[j];
            printf("   %s %s, %d lat\n", p[k].imie, p[k].nazwisko, p[k].wiek);
        }
    }
}

int wybierz_druzyne(struct pilkarz p[], struct druzyna d[], int ld)
{
    if (ld == 0) {
        printf("Brak druzyn\n");
        return -1;
    }
    wypisz_druzyny(p, d, ld);
    return wczytaj("Numer druzyny", 1, ld) - 1;
}

int utworz_druzyne(struct druzyna d[], int ld)
{
    if (ld == MAX_DRUZYN) {
        printf("Osiagnieto limit %d druzyn\n", MAX_DRUZYN);
        return ld;
    }
    printf("Nazwa: ");
    scanf(" %29[^\n]", d[ld].nazwa);
    printf("0 - TRAMPKARZ, 1 - JUNIOR, 2 - SENIOR\n");
    d[ld].kat = wczytaj("Kategoria", 0, 2);
    d[ld].liczba = 0;
    printf("Utworzono druzyne nr %d\n", ld + 1);
    return ld + 1;
}

void dodaj_do_druzyny(struct pilkarz p[], struct druzyna d[], int ld)
{
    int i, t;

    i = wybierz_pilkarza(p, d);
    if (i < 0)
        return;
    if (p[i].druzyna != -1) {
        printf("Pilkarz juz gra w druzynie %s\n", d[p[i].druzyna].nazwa);
        return;
    }
    t = wybierz_druzyne(p, d, ld);
    if (t < 0)
        return;
    if (d[t].liczba == MAX_W_DRUZYNIE) {
        printf("Druzyna ma juz %d pilkarzy\n", MAX_W_DRUZYNIE);
        return;
    }
    if (d[t].kat != p[i].kat) {
        printf("Kategoria pilkarza (%s) nie zgadza sie z kategoria druzyny (%s)\n",
               nazwy_kategorii[p[i].kat], nazwy_kategorii[d[t].kat]);
        return;
    }
    d[t].pilkarze[d[t].liczba] = i;
    d[t].liczba++;
    p[i].druzyna = t;
    printf("Dodano pilkarza do druzyny %s\n", d[t].nazwa);
}

void usun_z_druzyny(struct pilkarz p[], struct druzyna d[])
{
    int i, j, t;

    i = wybierz_pilkarza(p, d);
    if (i < 0)
        return;
    t = p[i].druzyna;
    if (t == -1) {
        printf("Pilkarz nie gra w zadnej druzynie\n");
        return;
    }
    j = 0;
    while (d[t].pilkarze[j] != i)
        j++;
    for (; j < d[t].liczba - 1; j++)
        d[t].pilkarze[j] = d[t].pilkarze[j + 1];
    d[t].liczba--;
    p[i].druzyna = -1;
    printf("Usunieto pilkarza z druzyny %s\n", d[t].nazwa);
}

enum rezultat oblicz_rezultat(struct mecz m)
{
    if (m.dane.wynik.gole1 > m.dane.wynik.gole2)
        return WYGRANA;
    if (m.dane.wynik.gole1 < m.dane.wynik.gole2)
        return PRZEGRANA;
    return REMIS;
}

void wypisz_mecz(struct mecz m, struct druzyna d[])
{
    printf("%s - %s: ", d[m.druzyna1].nazwa, d[m.druzyna2].nazwa);
    if (m.stan == ZAPLANOWANY)
        printf("ZAPLANOWANY\n");
    else if (m.stan == ROZEGRANY)
        printf("%d:%d, %s: %s\n", m.dane.wynik.gole1, m.dane.wynik.gole2,
               d[m.druzyna1].nazwa, nazwy_rezultatow[oblicz_rezultat(m)]);
    else
        printf("ODWOLANY, powod: %s\n", m.dane.powod);
}

void terminarz(struct liga *l, struct druzyna d[])
{
    int i;

    if (!l->utworzona) {
        printf("Liga nie zostala utworzona\n");
        return;
    }
    printf("Liga %s\n", nazwy_kategorii[l->kat]);
    for (i = 0; i < l->liczba_meczow; i++) {
        printf("%d. ", i + 1);
        wypisz_mecz(l->mecze[i], d);
    }
}

void dodaj_mecz(struct liga *l, int d1, int d2)
{
    l->mecze[l->liczba_meczow].druzyna1 = d1;
    l->mecze[l->liczba_meczow].druzyna2 = d2;
    l->mecze[l->liczba_meczow].stan = ZAPLANOWANY;
    l->liczba_meczow++;
}

void utworz_lige(struct liga *l, struct druzyna d[], int ld)
{
    int i, j;
    struct mecz tmp;

    if (l->utworzona) {
        printf("Liga juz istnieje\n");
        return;
    }
    printf("0 - TRAMPKARZ, 1 - JUNIOR, 2 - SENIOR\n");
    l->kat = wczytaj("Kategoria ligi", 0, 2);
    l->liczba_druzyn = 0;
    for (i = 0; i < ld; i++) {
        if (d[i].kat == l->kat) {
            l->druzyny[l->liczba_druzyn] = i;
            l->liczba_druzyn++;
        }
    }
    if (l->liczba_druzyn < 2) {
        printf("W tej kategorii sa mniej niz 2 druzyny\n");
        return;
    }

    l->liczba_meczow = 0;
    for (i = 0; i < l->liczba_druzyn; i++)
        for (j = i + 1; j < l->liczba_druzyn; j++)
            dodaj_mecz(l, l->druzyny[i], l->druzyny[j]);

    for (i = 0; i < l->liczba_meczow; i++) {
        j = rand() % l->liczba_meczow;
        tmp = l->mecze[i];
        l->mecze[i] = l->mecze[j];
        l->mecze[j] = tmp;
    }

    l->utworzona = 1;
    terminarz(l, d);
}

void utworz_mecz(struct liga *l, struct druzyna d[])
{
    int i, a, b;

    if (!l->utworzona) {
        printf("Najpierw utworz lige\n");
        return;
    }
    if (l->liczba_meczow == MAX_MECZOW) {
        printf("Osiagnieto limit %d meczow\n", MAX_MECZOW);
        return;
    }
    for (i = 0; i < l->liczba_druzyn; i++)
        printf("%d. %s\n", i + 1, d[l->druzyny[i]].nazwa);
    a = wczytaj("Pierwsza druzyna", 1, l->liczba_druzyn) - 1;
    b = wczytaj("Druga druzyna", 1, l->liczba_druzyn) - 1;
    if (a == b) {
        printf("Druzyny musza byc rozne\n");
        return;
    }
    dodaj_mecz(l, l->druzyny[a], l->druzyny[b]);
    printf("Utworzono mecz nr %d\n", l->liczba_meczow);
}

int wybierz_mecz(struct liga *l, struct druzyna d[])
{
    int i;

    if (!l->utworzona) {
        printf("Liga nie zostala utworzona\n");
        return -1;
    }
    terminarz(l, d);
    i = wczytaj("Numer meczu", 1, l->liczba_meczow) - 1;
    if (l->mecze[i].stan != ZAPLANOWANY) {
        printf("Ten mecz zostal juz rozegrany albo odwolany\n");
        return -1;
    }
    return i;
}

void wpisz_wynik(struct liga *l, struct druzyna d[])
{
    int i;
    struct mecz *m;

    i = wybierz_mecz(l, d);
    if (i < 0)
        return;
    m = &l->mecze[i];
    printf("Gole:\n");
    m->dane.wynik.gole1 = wczytaj(d[m->druzyna1].nazwa, 0, 99);
    m->dane.wynik.gole2 = wczytaj(d[m->druzyna2].nazwa, 0, 99);
    m->stan = ROZEGRANY;
    printf("Rezultat druzyny %s: %s\n", d[m->druzyna1].nazwa,
           nazwy_rezultatow[oblicz_rezultat(*m)]);
}

void odwolaj_mecz(struct liga *l, struct druzyna d[])
{
    int i;

    i = wybierz_mecz(l, d);
    if (i < 0)
        return;
    printf("Powod: ");
    scanf(" %49[^\n]", l->mecze[i].dane.powod);
    l->mecze[i].stan = ODWOLANY;
    printf("Mecz odwolany\n");
}

int main(void)
{
    struct pilkarz pilkarze[MAX_PILKARZY];
    struct druzyna druzyny[MAX_DRUZYN];
    struct liga liga;
    int liczba_druzyn = 0;
    int wybor;
    int i;

    srand(time(NULL));
    for (i = 0; i < MAX_PILKARZY; i++)
        pilkarze[i].aktywny = 0;
    liga.utworzona = 0;
    liga.liczba_meczow = 0;

    do {
        printf("\n1. Dodaj pilkarza\n");
        printf("2. Edytuj pilkarza\n");
        printf("3. Usun pilkarza\n");
        printf("4. Lista pilkarzy\n");
        printf("5. Utworz druzyne\n");
        printf("6. Dodaj pilkarza do druzyny\n");
        printf("7. Usun pilkarza z druzyny\n");
        printf("8. Lista druzyn\n");
        printf("9. Utworz lige i wygeneruj mecze\n");
        printf("10. Utworz mecz\n");
        printf("11. Wpisz wynik meczu\n");
        printf("12. Odwolaj mecz\n");
        printf("13. Terminarz i wyniki\n");
        printf("0. Koniec\n");
        wybor = wczytaj("Wybor", 0, 13);
        printf("\n");

        switch (wybor) {
        case 1: dodaj_pilkarza(pilkarze); break;
        case 2: edytuj_pilkarza(pilkarze, druzyny); break;
        case 3: usun_pilkarza(pilkarze, druzyny); break;
        case 4: wypisz_pilkarzy(pilkarze, druzyny); break;
        case 5: liczba_druzyn = utworz_druzyne(druzyny, liczba_druzyn); break;
        case 6: dodaj_do_druzyny(pilkarze, druzyny, liczba_druzyn); break;
        case 7: usun_z_druzyny(pilkarze, druzyny); break;
        case 8: wypisz_druzyny(pilkarze, druzyny, liczba_druzyn); break;
        case 9: utworz_lige(&liga, druzyny, liczba_druzyn); break;
        case 10: utworz_mecz(&liga, druzyny); break;
        case 11: wpisz_wynik(&liga, druzyny); break;
        case 12: odwolaj_mecz(&liga, druzyny); break;
        case 13: terminarz(&liga, druzyny); break;
        }
    } while (wybor != 0);

    return 0;
}