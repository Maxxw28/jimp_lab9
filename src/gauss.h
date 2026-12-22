#ifndef _GAUSS_H
#define _GAUSS_H

#include "mat_io.h"

/**
 * Zwraca 0 - elimnacja zakonczona sukcesem
 * Zwraca 1 - macierz osobliwa - dzielenie przez 0
 * Zwraca 2 - bledne rozmiary macierzy (A musi byc kwadratowa, b to wektor kolumnowy)
 */
int eliminate(Matrix *mat, Matrix *b);

#endif
