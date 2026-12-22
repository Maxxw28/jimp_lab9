#include "verify.h"
#include <stddef.h>
#include <math.h>

Matrix * copyMatrix(Matrix *mat) {
    int i, j;
    Matrix *copy = createMatrix(mat->r, mat->c);

    if (copy == NULL)
        return NULL;

    for (i = 0; i < mat->r; i++)
        for (j = 0; j < mat->c; j++)
            copy->data[i][j] = mat->data[i][j];

    return copy;
}

Matrix * multiplyMatrices(Matrix *A, Matrix *B) {
    int i, j, k;
    double sum;
    Matrix *result;

    if (A->c != B->r)
        return NULL;

    result = createMatrix(A->r, B->c);
    if (result == NULL)
        return NULL;

    for (i = 0; i < A->r; i++) {
        for (j = 0; j < B->c; j++) {
            sum = 0.0;
            for (k = 0; k < A->c; k++)
                sum += A->data[i][k] * B->data[k][j];
            result->data[i][j] = sum;
        }
    }

    return result;
}

double residualNorm(Matrix *A, Matrix *x, Matrix *b) {
    int i;
    double diff, norm = 0.0;
    Matrix *Ax;

    if (A->r != b->r || b->c != 1 || x->c != 1)
        return -1.0;

    Ax = multiplyMatrices(A, x);
    if (Ax == NULL)
        return -1.0;

    for (i = 0; i < b->r; i++) {
        diff = fabs(Ax->data[i][0] - b->data[i][0]);
        if (diff > norm)
            norm = diff;
    }

    freeMatrix(Ax);
    return norm;
}

int verifySolution(Matrix *A, Matrix *x, Matrix *b, double eps) {
    double norm = residualNorm(A, x, b);

    if (norm < 0.0)
        return 2;

    return (norm <= eps) ? 0 : 1;
}
