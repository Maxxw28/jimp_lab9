#include "gauss.h"
#include <math.h>

#define EPS 1e-12

/**
 * Eliminacja Gaussa z czesciowym wyborem elementu glownego.
 * W kazdej kolumnie k wybierany jest wiersz o najwiekszej wartosci
 * bezwzglednej elementu (spod przekatnej wlacznie) i zamieniany z wierszem k.
 *
 * Zwraca 0 - elimnacja zakonczona sukcesem
 * Zwraca 1 - macierz osobliwa - dzielenie przez 0
 * Zwraca 2 - bledne rozmiary macierzy
 */
int eliminate(Matrix *mat, Matrix *b){
    int n = mat->r;
    int i, j, k, p;
    double factor;
    double *tmp;

    if (mat->c != n || b->r != n || b->c != 1)
        return 2;

    for (k = 0; k < n; k++) {
        /* szukamy wiersza p z najwiekszym |element| w kolumnie k */
        p = k;
        for (i = k + 1; i < n; i++)
            if (fabs(mat->data[i][k]) > fabs(mat->data[p][k]))
                p = i;

        if (fabs(mat->data[p][k]) < EPS)
            return 1;

        /* zamiana wierszy k i p (w macierzy i w wektorze b) */
        if (p != k) {
            tmp = mat->data[k]; mat->data[k] = mat->data[p]; mat->data[p] = tmp;
            tmp = b->data[k];   b->data[k]   = b->data[p];   b->data[p]   = tmp;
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
