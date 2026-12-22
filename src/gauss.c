#include "gauss.h"
#include <math.h>

#define EPS 1e-12

/* Zamienia miejscami wiersze r1 i r2 (zamiana wskaznikow, wiec O(1)). */
static void swapRows(Matrix *m, int r1, int r2)
{
    double *tmp = m->data[r1];
    m->data[r1] = m->data[r2];
    m->data[r2] = tmp;
}

/* Zwraca numer wiersza (od k w dol) o najwiekszej wartosci bezwzglednej
 * elementu w kolumnie k albo -1, gdy wszystkie sa (prawie) zerowe. */
static int findPivotRow(Matrix *mat, int k)
{
    int i;
    int best = k;
    for (i = k + 1; i < mat->r; i++)
        if (fabs(mat->data[i][k]) > fabs(mat->data[best][k]))
            best = i;
    if (fabs(mat->data[best][k]) < EPS)
        return -1;
    return best;
}

/**
 * Eliminacja Gaussa z czesciowym wyborem elementu glownego.
 * Wersja uzgodniona po scaleniu galezi diag_elem1 i diag_elem2.
 *
 * Zwraca 0 - elimnacja zakonczona sukcesem
 * Zwraca 1 - macierz osobliwa - dzielenie przez 0
 * Zwraca 2 - bledne rozmiary macierzy
 */
int eliminate(Matrix *mat, Matrix *b)
{
    int n = mat->r;
    int i, j, k;
    int pivot;
    double factor;

    if (mat->c != n || b->r != n || b->c != 1)
        return 2;

    for (k = 0; k < n; k++)
    {
        pivot = findPivotRow(mat, k);
        if (pivot < 0)
            return 1;

        if (pivot != k)
        {
            swapRows(mat, k, pivot);
            swapRows(b, k, pivot);
        }

        for (i = k + 1; i < n; i++)
        {
            factor = mat->data[i][k] / mat->data[k][k];
            for (j = k; j < n; j++)
                mat->data[i][j] -= factor * mat->data[k][j];
            b->data[i][0] -= factor * b->data[k][0];
        }
    }

    return 0;
}
