#include "backsubst.h"
#include <math.h>

#define EPS 1e-12

/**
 * Podstawienie wsteczne dla ukladu z macierza gorna trojkatna.
 * Niewiadome liczone sa od ostatniej do pierwszej.
 *
 * Zwraca 0 - wsteczne podstawienie zakonczone sukcesem
 * Zwraca 1 - błąd dzielenia przez 0 (element na diagonali = 0)
 * Zwraca 2 - błąd nieprawidłowych rozmiarów macierzy
 */
int  backsubst(Matrix *x, Matrix *mat, Matrix *b) {
    int n = mat->r;
    int i, j;
    double sum;

    if (mat->c != n || b->r != n || b->c != 1 || x->r != n || x->c != 1)
        return 2;

    for (i = n - 1; i >= 0; i--) {
        if (fabs(mat->data[i][i]) < EPS)
            return 1;

        sum = b->data[i][0];
        for (j = i + 1; j < n; j++)
            sum -= mat->data[i][j] * x->data[j][0];

        x->data[i][0] = sum / mat->data[i][i];
    }

    return 0;
}
