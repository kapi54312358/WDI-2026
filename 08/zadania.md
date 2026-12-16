# 1. **Które skrzyżowanie ma najwięcej połączeń?**

Napisz program w C analizujący połączenia w grafie zapisanym macierzą incydencji. Dane wczytuj z klawiatury, a wyniki wypisz w konsoli. Użyj tablic o stałej pojemności, bez dynamicznej alokacji pamięci.

### Cel zadania

Małe osiedle opisujemy jako **graf nieskierowany**. Wierzchołki oznaczają skrzyżowania, a krawędzie — drogi łączące pary skrzyżowań. Każdą drogą można poruszać się w obu kierunkach.

Zbuduj macierz incydencji grafu. Na jej podstawie znajdź skrzyżowanie, z którego wychodzi najwięcej dróg, i wypisz jego bezpośrednich sąsiadów.

### Dane wejściowe

Wczytaj:

- liczbę wierzchołków `n`, od 2 do 6;
- liczbę krawędzi `m`, od 0 do 6;
- następnie `m` par liczb `u v`, opisujących końce kolejnych krawędzi.

Wierzchołki mają numery od 1 do `n`. W parze występują dwa różne numery. Żadna para nie powtarza się, również w odwrotnej kolejności. Graf może zawierać osobne części lub wierzchołki bez żadnego połączenia. Możesz zakładać, że dane spełniają te warunki.

### Jak zapisać graf w tablicy?

Zdefiniuj stałą symboliczną `MAKS` o wartości 6. Użyj tablicy `incydencja[MAKS][MAKS]`, której aktywny fragment ma `n` wierszy i `m` kolumn:

- **wiersz** odpowiada jednemu wierzchołkowi;
- **kolumna** odpowiada jednej krawędzi, w kolejności wczytywania;
- `1` oznacza, że wierzchołek jest końcem danej krawędzi;
- `0` oznacza, że wierzchołek nie jest końcem tej krawędzi.

Każda kolumna ma dokładnie dwie jedynki, ponieważ każda droga łączy dwa różne skrzyżowania. Przykładowo krawędź `1 3` daje jedynki w wierszach odpowiadających wierzchołkom 1 i 3, w tej samej kolumnie.

Numer użytkownika zamień na indeks: wierzchołek 1 zajmuje wiersz 0. Stopnie wierzchołków i listę sąsiadów ustalaj z gotowej macierzy incydencji.

### Co ma wypisać program?

1. Macierz incydencji: wiersze według numerów wierzchołków, kolumny według kolejności krawędzi. Dla `m = 0` zamiast pustych wierszy wypisz `brak krawedzi`.
2. Stopień każdego wierzchołka, czyli liczbę wychodzących z niego dróg, w kolejności od 1 do `n`.
3. Numer wierzchołka o największym stopniu. Przy remisie wybierz **najmniejszy numer**.
4. Numery jego bezpośrednich sąsiadów, rosnąco. Jeśli sąsiadów nie ma, wypisz `brak`.

### Przykład

Wejście:

```text
4 3
1 2
1 3
3 4
```

Drogi tworzą układ `2 — 1 — 3 — 4`. Kolejne kolumny opisują krawędzie `(1, 2)`, `(1, 3)` i `(3, 4)`:

| Wierzchołek | Krawędź 1 | Krawędź 2 | Krawędź 3 |
| --- | ---: | ---: | ---: |
| 1 | 1 | 1 | 0 |
| 2 | 1 | 0 | 0 |
| 3 | 0 | 1 | 1 |
| 4 | 0 | 0 | 1 |

Wyjście:

```text
Macierz incydencji:
1 1 0
1 0 0
0 1 1
0 0 1
Stopnie: 2 1 2 1
Wybrany wierzcholek: 1
Sasiedzi: 2 3
```

Wierzchołki 1 i 3 mają po dwie drogi. Obowiązuje mniejszy numer, dlatego wybieramy 1. Jego sąsiadami są 2 i 3; wierzchołek 4 nie jest bezpośrednim sąsiadem 1.

### Wskazówki i sprawdzenie działania

- Przed zapisaniem krawędzi wyzeruj używaną część tablicy.
- Przyjrzyj się jednemu wierszowi: co oznacza suma jego elementów?
- Aby odczytać sąsiada wybranego wierzchołka, znajdź kolumnę z jedynką w jego wierszu, a następnie drugi wiersz z jedynką w tej kolumnie.
- Dla grafu bez krawędzi wszystkie stopnie wynoszą 0, wybrany wierzchołek ma numer 1, a lista sąsiadów jest pusta.
- Sprawdź graf z odizolowanym wierzchołkiem. Nie zakładaj, że wszystkie skrzyżowania są połączone.

# 2. **Punkt siodłowy metodą min–max**

Napisz program w C znajdujący punkty siodłowe macierzy metodą min–max. Dane wczytuj z klawiatury, a wyniki wypisz w konsoli. Użyj tablic o stałej pojemności, bez dynamicznej alokacji pamięci.

### Cel zadania

Wczytaj macierz i znajdź wszystkie jej punkty siodłowe.

**W tym zadaniu punktem siodłowym jest element, który jednocześnie jest najmniejszy w swoim wierszu i największy w swojej kolumnie.** Dopuszczamy równe wartości: element nie musi być jedynym minimum wiersza ani jedynym maksimum kolumny.

### Dane wejściowe

Wczytaj liczbę wierszy `w` i kolumn `k`, każdą od 1 do 6. Następnie wczytaj `w × k` liczb całkowitych z przedziału od `-9` do `9`, wierszami.

Zdefiniuj stałą symboliczną `MAKS` o wartości 6. Dane przechowuj w tablicy `macierz[MAKS][MAKS]`. Obliczenia wykonuj wyłącznie w aktywnym fragmencie `w × k`.

### Wymagana metoda

Zastosuj metodę **maximin–minimax**:

- ustal minimum każdego wiersza, a następnie **największe z minimów wierszy** — `maximin`;
- ustal maksimum każdej kolumny, a następnie **najmniejsze z maksimów kolumn** — `minimax`.

Jeżeli `maximin` i `minimax` są równe, macierz ma punkty siodłowe o tej wspólnej wartości. Jeżeli są różne, punktu siodłowego nie ma. Równość wartości nie kończy zadania: trzeba jeszcze wskazać wszystkie komórki spełniające definicję.

Możesz korzystać z pomocniczych tablic jednowymiarowych na minima wierszy i maksima kolumn.

### Co ma wypisać program?

1. Minima kolejnych wierszy.
2. Maksima kolejnych kolumn.
3. Wartości `maximin` i `minimax`.
4. Wszystkie punkty siodłowe jako trójki: **numer wiersza, numer kolumny, wartość**. Wypisuj je w kolejności wierszy, a w obrębie wiersza — rosnących kolumn.

Jeżeli nie ma punktu siodłowego, wypisz `brak`. Współrzędne w wyniku licz od 1.

### Przykład z punktem siodłowym

Wejście:

```text
3 4
3 5 4 6
2 4 1 7
1 3 2 5
```

Wyjście:

```text
Minima wierszy: 3 1 1
Maksima kolumn: 3 5 4 7
Maximin: 3
Minimax: 3
Punkty siodlowe:
1 1 3
```

Liczba 3 z pierwszego wiersza i pierwszej kolumny jest minimum wiersza `3 5 4 6` oraz maksimum kolumny `3 2 1`.

### Przykład bez punktu siodłowego

Wejście:

```text
2 2
1 4
3 2
```

Wyjście:

```text
Minima wierszy: 1 2
Maksima kolumn: 3 4
Maximin: 2
Minimax: 3
Punkty siodlowe:
brak
```

### Wskazówki i sprawdzenie działania

- Początkowe minimum lub maksimum przyjmuj z rzeczywistego elementu rozpatrywanego wiersza albo kolumny. Zero może nie występować w danych.
- Uwzględnij wszystkie powtórzenia. Jeżeli cała macierz ma wartość 5, każda jej komórka jest punktem siodłowym.
- Sprawdź macierz prostokątną, pojedynczy wiersz, pojedynczą kolumnę i dane zawierające wyłącznie liczby ujemne.
- Oba warunki mają być spełnione w tej samej komórce. Samo minimum wiersza jest niewystarczające.

# 3. **Mnożenie macierzy w dwóch tablicach 6 × 6**

Napisz program w C realizujący opisane poniżej operacje na dwóch macierzach. Dane wczytuj z klawiatury, a wyniki wypisz w konsoli. Użyj tablic o stałej pojemności, bez dynamicznej alokacji pamięci.

### Cel zadania

Napisz program pozwalający ustawić wymiary dwóch macierzy, wypełnić je ręcznie albo losowo, wyświetlić i pomnożyć.

**Użyj dokładnie dwóch tablic dwuwymiarowych: `A[MAKS][MAKS]` oraz `B[MAKS][MAKS]`, gdzie `MAKS` ma wartość 6.** Iloczyn obliczaj i wypisuj element po elemencie. Wyniku nie przechowuj w trzeciej tablicy dwuwymiarowej i nie nadpisuj nim macierzy wejściowych.

### Pojemność tablicy a aktualny rozmiar macierzy

Tablice przez cały czas mają pojemność `6 × 6`, natomiast aktualne wymiary macierzy przechowuj w zmiennych. Przykładowo macierz `A` o rozmiarze `2 × 3` zajmuje tylko:

```text
A[0][0] A[0][1] A[0][2]
A[1][0] A[1][1] A[1][2]
```

Jest to aktywna **podtablica**, zaczynająca się od lewego górnego rogu tablicy. Pozostałe komórki nie biorą udziału we wczytywaniu, losowaniu, wypisywaniu ani mnożeniu. Zmiana wymiarów zmienia granice pracy pętli, a nie deklaracje tablic.

### Wymagany sposób realizacji

Zadeklaruj stałe symboliczne i zmienne globalne:

```c
#define MAKS 6
#define MIN_WARTOSC (-9)
#define MAX_WARTOSC 9

int A[MAKS][MAKS];
int B[MAKS][MAKS];

int wiersze_A = 0, kolumny_A = 0;
int wiersze_B = 0, kolumny_B = 0;
int wypelniona_A = 0, wypelniona_B = 0;
```

Funkcje mają pracować na tych tablicach przez ich **indeksy** i korzystać z globalnych wymiarów. Nie twórz dodatkowych kopii macierzy ani tablic o rozmiarze zależnym od danych.

Zaimplementuj poniższe funkcje. Argument `nr` ma wartość `1` dla macierzy `A` i `2` dla macierzy `B`.

```c
void ustaw_wymiary(void);
void wczytaj_macierz(int nr);
void losuj_macierz(int nr);
void wypisz_macierz(int nr);
int element_iloczynu(int wiersz, int kolumna);
void mnoz_macierze(void);
```

| Funkcja | Wymagane działanie |
| --- | --- |
| `ustaw_wymiary` | Wczytuje cztery wymiary, sprawdza zakres i zapisuje poprawną konfigurację. |
| `wczytaj_macierz` | Wypełnia ręcznie cały aktywny fragment wybranej macierzy, wierszami. |
| `losuj_macierz` | Wypełnia cały aktywny fragment wybranej macierzy losowymi liczbami z przedziału `-9`–`9`, łącznie z granicami. |
| `wypisz_macierz` | Wyświetla wyłącznie aktualne wiersze i kolumny wybranej macierzy. |
| `element_iloczynu` | Zwraca pojedynczy element wyniku o podanych indeksach, liczonych od zera. |
| `mnoz_macierze` | Sprawdza możliwość mnożenia, wyświetla macierze wejściowe i wypisuje cały wynik, korzystając z `element_iloczynu`. |

### Obsługa programu

Program działa w pętli i udostępnia menu:

```text
1 - ustaw wymiary A i B
2 - wypelnij A recznie
3 - wypelnij B recznie
4 - wypelnij A losowo
5 - wypelnij B losowo
6 - wyswietl A i B
7 - pomnoz A przez B
0 - zakoncz
```

Obowiązują następujące reguły:

- Wymiary wczytuj w kolejności: `wiersze_A kolumny_A wiersze_B kolumny_B`. Każdy musi należeć do zakresu 1–6.
- Gdy choć jeden wymiar jest błędny, odrzuć całą nową konfigurację i zachowaj poprzednią.
- Po każdej zaakceptowanej konfiguracji uznaj obie macierze za niewypełnione. Użytkownik ma je ponownie wczytać lub wylosować przed mnożeniem, także po zmniejszeniu rozmiaru.
- Wypełnianie i wyświetlanie wymagają wcześniejszego ustawienia wymiarów. Wyświetlanie zawartości wymaga też wypełnienia danej macierzy.
- Ręcznie podawane wartości także należą do zakresu `-9`–`9`. W razie błędnej wartości ponów odczyt tej komórki.
- Każdą macierz można uzupełnić innym sposobem: np. `A` ręcznie, a `B` losowo. Ponowne wypełnienie zastępuje cały jej aktywny fragment.
- Mnożenie jest możliwe tylko wtedy, gdy obie macierze są wypełnione i `kolumny_A == wiersze_B`. W pozostałych przypadkach wypisz przyczynę i wróć do menu.
- Wynik ma `wiersze_A` wierszy i `kolumny_B` kolumn. Obliczaj go przy każdym wywołaniu opcji 7, bez zmieniania `A` i `B`.

### Losowanie — potrzebne narzędzia

Użyj `rand()` i `srand(...)` z `<stdlib.h>`. Ziarno możesz ustawić na podstawie `time(NULL)` z `<time.h>`. Zrób to **jednokrotnie na początku programu**, a nie przy losowaniu każdej komórki lub każdej macierzy.

Funkcja `losuj_macierz` ma wypełniać wszystkie komórki aktualnej macierzy, a nie losować tylko jednej liczby. Sposób przeliczenia wyniku `rand()` na podany przedział opracuj samodzielnie.

### Przykład ręcznego sprawdzenia

Ustaw wymiary:

```text
2 3 3 2
```

Wypełnij macierz `A`:

```text
1 2 0
-1 3 1
```

Wypełnij macierz `B`:

```text
2 1
0 4
5 -2
```

Po wybraniu mnożenia wynik powinien być następujący:

```text
Iloczyn (2 x 2):
2 9
3 9
```

Przykładowo element wyniku w pierwszym wierszu i drugiej kolumnie to `1 * 1 + 2 * 4 + 0 * (-2) = 9`.

Całą próbę można odtworzyć przez wybranie kolejno: **1** i podanie wymiarów, **2** i podanie `A`, **3** i podanie `B`, a następnie **7**. Możliwość ręcznego wpisania tych danych jest obowiązkową częścią programu.

### Na co zwrócić uwagę?

- Wszystkie pętle mają korzystać z aktualnych wymiarów, a nie zawsze z liczby 6.
- Akumulator pojedynczego elementu wyniku zaczynaj od zera dla każdej nowej pary indeksów.
- Sprawdź iloczyn `1 × 6` i `6 × 1` oraz iloczyn `6 × 1` i `1 × 6`: mają różne rozmiary wyników.
- Pomnożenie przez odpowiednią macierz jednostkową powinno zachować macierz, a przez macierz zerową — dać same zera.
- Sprawdź niezgodne rozmiary oraz próbę mnożenia bez ponownego wypełnienia po zmianie wymiarów.
- Wynik losowania sprawdzaj na podstawie wypisanych `A` i `B`; nie zakładaj z góry konkretnych wylosowanych liczb.

# 4. **Kto może siedzieć obok kogo?**

Napisz program w C znajdujący ustawienia osób spełniające podane warunki. Dane wczytuj z klawiatury, a wyniki wypisz w konsoli. Użyj tablic o stałej pojemności, bez dynamicznej alokacji pamięci.

### Cel zadania

W jednym rzędzie jest `n` miejsc. Masz ustawić na nich `n` różnych osób tak, aby jednocześnie spełnić wszystkie podane warunki dotyczące sąsiedztwa i kolejności.

Osoby oznaczamy kolejnymi literami od `A`: dla `n = 3` są to `A`, `B`, `C`, a dla `n = 5` — `A`, `B`, `C`, `D`, `E`. Każda osoba zajmuje dokładnie jedno miejsce i występuje w ustawieniu raz.

### Dane wejściowe

Wczytaj:

- liczbę osób `n`, od 3 do 8;
- liczbę warunków `m`, od 0 do 12;
- następnie `m` warunków, każdy w postaci `typ osoba_1 osoba_2`.

Litery wskazują dwie różne osoby spośród pierwszych `n` liter alfabetu. Możesz zakładać poprawny format warunków. Warunki mogą się powtarzać albo być sprzeczne.

### Znaczenie warunków

| Warunek | Znaczenie | Co trzeba sprawdzić w ustawieniu? |
| --- | --- | --- |
| `S A B` | A i B siedzą bezpośrednio obok siebie, w dowolnej kolejności. | Ich pozycje różnią się o 1. |
| `P A B` | A siedzi na lewo od B, niekoniecznie bezpośrednio obok. | Pozycja A jest mniejsza od pozycji B. |

Jest to **rząd, a nie okrąg**: pierwsze i ostatnie miejsce nie są sąsiednie. `S A B` znaczy to samo co `S B A`, natomiast `P A B` i `P B A` oznaczają przeciwne wymagania.

Ustawienia czytaj od lewej do prawej. `ABC` i `CBA` są różnymi ustawieniami. Każde ustawienie licz tylko raz, niezależnie od liczby zapisanych warunków.

### Co ma wypisać program?

W pierwszym wierszu wypisz liczbę ustawień spełniających **wszystkie warunki jednocześnie**.

W drugim wypisz alfabetycznie pierwsze poprawne ustawienie jako ciąg liter bez spacji. Porównuj ustawienia od lewej do prawej: `ABCD` jest wcześniejsze niż `ABDC`, a każde ustawienie zaczynające się od `A` jest wcześniejsze od zaczynającego się od `B`.

Jeżeli nie ma poprawnego ustawienia, wypisz:

```text
0
brak
```

### Przykład

Wejście:

```text
3 2
S A B
P A C
```

Wyjście:

```text
2
ABC
```

Pasują `ABC` i `BAC`. W obu A i B siedzą obok siebie, a A znajduje się na lewo od C. Ustawienie `ACB` spełnia `P A C`, ale nie spełnia `S A B`, ponieważ między A i B siedzi C.

### Przykład sprzecznych warunków

Wejście:

```text
3 2
P A B
P B A
```

Wyjście:

```text
0
brak
```

A nie może jednocześnie siedzieć na lewo i na prawo od B.

### Podpowiedź: jak zacząć?

Rozwiązanie obejmuje **tworzenie ustawień** oraz **sprawdzanie warunków dla każdego gotowego ustawienia**.

Do tworzenia ustawień przyda się tablica przechowująca osoby na kolejnych miejscach oraz tablica informująca, które osoby zostały już użyte. Możesz budować rząd od lewej strony: na aktualne miejsce wybierać kolejno jedną z nieużytych osób. Gdy sprawdzisz wszystkie możliwości po takim wyborze, zwolnij tę osobę i rozpatrz kolejną. Takie cofanie wyboru pozwala wygenerować permutacje; można je zapisać w funkcji rekurencyjnej.

Nie musisz szukać sposobu ograniczającego liczbę generowanych ustawień. Dla maksymalnych 8 osób jest ich `8! = 40320`, więc możesz sprawdzić każde pełne ustawienie.

Do sprawdzania warunków pomocna jest druga informacja: **na którym miejscu siedzi dana osoba**. Dla ustawienia `BAC`:

| Osoba | Indeks miejsca, liczony od 0 |
| --- | ---: |
| A | 1 |
| B | 0 |
| C | 2 |

Z takiej tablicy pozycji łatwo odczytać, że A i B są sąsiadami, a A siedzi przed C. Możesz przechowywać osoby jako liczby: `A` odpowiada 0, `B` odpowiada 1 itd.; zapis `litera - 'A'` zamienia oznaczenie osoby na indeks.

Jeśli podczas budowania ustawień próbujesz osoby w kolejności `A`, `B`, `C` itd., pełne ustawienia pojawią się w kolejności alfabetycznej. Wtedy wystarczy zapamiętać pierwsze poprawne ustawienie, ale nadal trzeba policzyć wszystkie pozostałe poprawne.

### Na co zwrócić uwagę?

- Nie kończ programu po znalezieniu pierwszego wyniku: potrzebna jest również liczba wszystkich wyników.
- Powtórzenie warunku nie powoduje ponownego liczenia tego samego ustawienia.
- Przy cofaniu wyboru osoba musi znów stać się dostępna dla następnych prób.
- Sprawdź `n = 4`, `m = 0`: wynikiem ma być `24` i `ABCD`.
- Sprawdź osobno sam warunek sąsiedztwa, sam warunek kolejności oraz warunki sprzeczne.
