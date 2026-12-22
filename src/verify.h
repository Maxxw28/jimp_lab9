#ifndef _VERIFY_H
#define _VERIFY_H

#include "mat_io.h"


Matrix * copyMatrix(Matrix *mat);


Matrix * multiplyMatrices(Matrix *A, Matrix *B);


double residualNorm(Matrix *A, Matrix *x, Matrix *b);

int verifySolution(Matrix *A, Matrix *x, Matrix *b, double eps);

#endif
