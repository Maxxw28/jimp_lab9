# jimp_lab9 - Rozwiazywanie ukladow rownan liniowych (Gauss)

Laboratorium 9 z JiMP - zarzadzanie wersjami oprogramowania (Git).
Program rozwiazuje uklad rownan liniowych `A * x = b` metoda eliminacji Gaussa
z czesciowym wyborem elementu glownego i podstawieniem wstecznym, a nastepnie
weryfikuje wynik (liczy residuum `max |A*x - b|`).

## Zespol

| Osoba     | Imie i nazwisko            | GitHub | Zakres pracy |
|-----------|----------------------------|--------|--------------|
| Student A | Maksymilian Wyżykowski     | Maxxw28| podstawienie wsteczne (`backsubst.c`), galaz `diag_elem1`, testy: zamiana wierszy |
| Student B | Oliver Kołacki             |okolacki| eliminacja Gaussa (`gauss.c`), galaz `diag_elem2`, rozwiazanie konfliktu, testy: uklady 3x3 i 4x4 |
| Student C | Mateusz Ostrowski          |wertezaj| modul weryfikacji (`verify.c`), obsluga bledow w `main.c`, cel `make test`, README |

## Kompilacja i uruchomienie

```
make            # kompilacja do bin/gauss
make test       # kompilacja + wszystkie testy
./bin/gauss dane/A dane/b
```

## Format danych

Plik z macierza: w pierwszej linii liczba wierszy i kolumn, potem elementy wierszami.

```
2 2
1.0 2.0 3.1 4.125
```

Wektor `b` to macierz o jednej kolumnie (`n 1`).

## Struktura projektu

| Plik | Zawartosc |
|------|-----------|
| `src/main.c` | wczytanie danych, wywolanie algorytmu, wypisanie wyniku i weryfikacji |
| `src/mat_io.c/.h` | odczyt, wypisywanie, tworzenie i zwalnianie macierzy |
| `src/gauss.c/.h` | eliminacja Gaussa z czesciowym wyborem elementu glownego |
| `src/backsubst.c/.h` | podstawienie wsteczne |
| `src/verify.c/.h` | kopiowanie, mnozenie macierzy, norma residuum, weryfikacja rozwiazania |
| `dane/A`, `dane/b` | przykladowy uklad z zadania |
| `dane/testy/*/` | zestawy testowe: `A`, `b`, `wynik.txt` (oczekiwany wydruk programu) |

## Kody bledow

* `eliminate()` - 0 sukces, 1 macierz osobliwa, 2 bledne rozmiary,
* `backsubst()` - 0 sukces, 1 zero na przekatnej, 2 bledne rozmiary,
* `verifySolution()` - 0 rozwiazanie poprawne, 1 niepoprawne, 2 bledne rozmiary.

## Testy

`make test` uruchamia program dla kazdego katalogu `dane/testy/<nazwa>/` i porownuje
wydruk z plikiem `wynik.txt`. Aby dodac nowy test, utworz katalog z plikami `A`, `b`
oraz `wynik.txt` (wynik wygenerowany programem i sprawdzony recznie).

Zestawy: `zamiana_wierszy`, `zero_na_przekatnej`, `uklad_3x3`, `uklad_4x4`,
`macierz_osobliwa`, `przyklad_z_zadania`.
