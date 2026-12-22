#include "gauss.h"
#include "backsubst.h"
#include "mat_io.h"
#include "verify.h"
#include <stdlib.h>
#include <stdio.h>

#define VERIFY_EPS 1e-9

int main(int argc, char ** argv) {
	int res;
	int status = 0;
	Matrix * A;
	Matrix * b;
	Matrix * A0;   
	Matrix * b0;   
	Matrix * x;

	if (argc < 3) {
		fprintf(stderr, "Uzycie: %s plik_macierzy_A plik_wektora_b\n", argv[0]);
		return -3;
	}

	A = readFromFile(argv[1]);
	b = readFromFile(argv[2]);

	if (A == NULL) {
		if (b != NULL) freeMatrix(b);
		return -1;
	}
	if (b == NULL) {
		freeMatrix(A);
		return -2;
	}
	printToScreen(A);
	printToScreen(b);

	A0 = copyMatrix(A);
	b0 = copyMatrix(b);

	res = eliminate(A, b);
	if (res == 1) {
		fflush(stdout);
		fprintf(stderr, "Blad: macierz osobliwa (dzielenie przez 0) - uklad nie ma jednoznacznego rozwiazania.\n");
		status = 1;
	} else if (res == 2) {
		fflush(stdout);
		fprintf(stderr, "Blad: nieprawidlowe rozmiary macierzy (A musi byc kwadratowa, b - wektorem kolumnowym).\n");
		status = 2;
	} else {
		x = createMatrix(b->r, 1);
		if (x != NULL) {
			res = backsubst(x, A, b);
			if (res == 0) {
				printToScreen(x);
				if (A0 != NULL && b0 != NULL) {
					if (verifySolution(A0, x, b0, VERIFY_EPS) == 0)
						printf("Weryfikacja Ax = b: OK (residuum <= 1e-9)\n");
					else
						printf("Weryfikacja Ax = b: BLAD (residuum > 1e-9)\n");
				}
			} else {
				fflush(stdout);
				fprintf(stderr, "Blad podstawienia wstecznego (kod %d).\n", res);
				status = 3;
			}
			freeMatrix(x);
		} else {
			fprintf(stderr, "Błąd! Nie mogłem utworzyć wektora wynikowego x.\n");
			status = 4;
		}
	}

	if (A0 != NULL) freeMatrix(A0);
	if (b0 != NULL) freeMatrix(b0);
	freeMatrix(A);
	freeMatrix(b);

	return status;
}
