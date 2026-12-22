#include "gauss.h"
#include <math.h>

#define EPS 1e-12

/**
 * Eliminacja Gaussa (bez wyboru elementu glownego).
 * Sprowadza macierz mat do postaci gornotrojkatnej, wykonujac te same
 * operacje na wektorze prawych stron b.
 *
 * Zwraca 0 - elimnacja zakonczona sukcesem
 * Zwraca 1 - macierz osobliwa - dzielenie przez 0
 * Zwraca 2 - bledne rozmiary macierzy
 */
int eliminate(Matrix *mat, Matrix *b){
    int n = mat->r;
    int i, j, k;
    double factor;

    if (mat->c != n || b->r != n || b->c != 1)
        return 2;

    for (k = 0; k < n; k++) {
        if (fabs(mat->data[k][k]) < EPS)
            return 1;

        for (i = k + 1; i < n; i++) {
            factor = mat->data[i][k] / mat->data[k][k];
            for (j = k; j < n; j++)
                mat->data[i][j] -= factor * mat->data[k][j];
            b->data[i][0] -= factor * b->data[k][0];
        }
    }

    return 0;
}
