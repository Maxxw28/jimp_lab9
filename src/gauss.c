#include "gauss.h"
#include <math.h>

#define EPS 1e-12

/* Zamienia miejscami wiersze r1 i r2 (zamiana wskaznikow, wiec O(1)). */
static void swapRows(Matrix *m, int r1, int r2) {
    double *tmp = m->data[r1];
    m->data[r1] = m->data[r2];
    m->data[r2] = tmp;
}

/* Zwraca numer pierwszego wiersza (od k w dol) z niezerowym elementem
 * w kolumnie k albo -1, gdy takiego nie ma. */
static int findPivotRow(Matrix *mat, int k) {
    int i;
    for (i = k; i < mat->r; i++)
        if (fabs(mat->data[i][k]) > EPS)
            return i;
    return -1;
}

/**
 * Eliminacja Gaussa z wyborem elementu glownego (pierwszy niezerowy).
 *
 * Zwraca 0 - elimnacja zakonczona sukcesem
 * Zwraca 1 - macierz osobliwa - dzielenie przez 0
 * Zwraca 2 - bledne rozmiary macierzy
 */
int eliminate(Matrix *mat, Matrix *b){
    int n = mat->r;
    int i, j, k;
    int pivot;
    double factor;

    if (mat->c != n || b->r != n || b->c != 1)
        return 2;

    for (k = 0; k < n; k++) {
        pivot = findPivotRow(mat, k);
        if (pivot < 0)
            return 1;

        if (pivot != k) {
            swapRows(mat, k, pivot);
            swapRows(b, k, pivot);
        }

        for (i = k + 1; i < n; i++) {
            factor = mat->data[i][k] / mat->data[k][k];
            for (j = k; j < n; j++)
                mat->data[i][j] -= factor * mat->data[k][j];
            b->data[i][0] -= factor * b->data[k][0];
        }
    }

    return 0;
}
