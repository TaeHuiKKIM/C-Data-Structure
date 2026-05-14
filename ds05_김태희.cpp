#include <stdio.h>

typedef struct {
	int coef; //???
	int expon; //????
} polynomial;

void add(polynomial A[], int nA, polynomial B[], int nB, polynomial C[], int* nC) {
	int i = 0, j = 0, k = 0;
	while (i < nA && j < nB) {
		if (A[i].expon > B[j].expon) { //A?? ?????? ?? ???
			C[k++] = A[i++];

		}
		else if (A[i].expon < B[j].expon) { //B?? ?????? ?? ???
			C[k++] = B[j++];
		}
		else { //?????? ??????
			int sum = A[i].coef + B[j].coef; //???? ????? 0??? ??????? ??????? ?????? sum ???
			if (sum != 0) {
				C[k].coef = sum;
				C[k].expon = A[i].expon;
				k++;
			}
			i++;
			j++;
		}
	}
	// ??????? ???��? A?? B ?? ??? ????? ?? ?????? ?????? ???? ?? ???
	for (; i < nA; i++) C[k++] = A[i];
	for (; j < nB; j++) C[k++] = B[j];
	*nC = k;
}

int main() {
	polynomial A[100], B[100], C[200];
	int nA, nB, nC;

	FILE* fa, * fb, * fc;

	if (fopen_s(&fa, "a.txt", "r") != 0) return 1;
	if (fopen_s(&fb, "b.txt", "r") != 0) return 1;
	if (fopen_s(&fc, "c.txt", "w") != 0) return 1;

	// a.txt ?��?
	fscanf_s(fa, "%d", &nA, 100);
	for (int i = 0; i < nA; i++) fscanf_s(fa, "%d %d", &A[i].coef, &A[i].expon, 100);

	// b.txt ?��?
	fscanf_s(fb, "%d", &nB, 100); //문자열은 마지막에 숫자 넣어야함
	for (int i = 0; i < nB; i++) fscanf_s(fb, "%d %d", &B[i].coef, &B[i].expon, 100);

	// ???? 
	add(A, nA, B, nB, C, &nC);

	// c.txt ???
	fprintf(fc, "??????��? 2024017691 ??????\n");
	fprintf(fc, "%d\n", nC); //문자열은 개수 넣어야함
	for (int i = 0; i < nC; i++) {
		fprintf(fc, "%d %d  ", C[i].coef, C[i].expon);
	}

	fclose(fa);
	fclose(fb);
	fclose(fc);

	return 0;
}