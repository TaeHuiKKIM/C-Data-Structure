#include <stdio.h>
#include <stdlib.h>

typedef struct {
	int row;
	int col;
	int value;
}Term;

void fastTranspose(Term a[], Term b[]) {
	int row_terms[100], starting_pos[100];
	int i, j, num_cols = a[0].col, num_terms = a[0].value;

	b[0].row = num_cols;
	b[0].col = a[0].row;
	b[0].value = num_terms;

	if (num_terms > 0) {
		for (i = 0; i < num_cols; i++) row_terms[i] = 0;
		for (i = 0; i <= num_terms; i++) row_terms[a[i].col]++;

		starting_pos[0] = 1;

		for (i = 1; i < num_cols; i++)
			starting_pos[i] = starting_pos[i - 1] + row_terms[i - 1];

		for (i = 1; i <= num_terms; i++) {
			j = starting_pos[a[i].col]++; //이거 잘 안외워짐
			b[j].row = a[i].col;
			b[j].col = a[i].row;
			b[j].value = a[i].value;
		}
	}
}
int main(void) {
	printf("컴퓨터학부 2024017691 김태희\n");

	int m, n, count = 0;
	FILE* fpin, * fpout;

	if (fopen_s(&fpin, "in.txt", "r") != 0) return 1;
	fscanf_s(fpin, "%d %d", &m, &n);

	int** arr = (int**)malloc(sizeof(int*) * n); //이것도 좀 빡셈

	for (int i = 0; i < m; i++) {
		arr[i] = (int*)malloc(sizeof(int) * n);
	}

	for (int i = 0; i < m; i++) {
		for (int j = 0; j < n; j++) {
			fscanf_s(fpin, "%d", &arr[i][j]);
			if (arr[i][j] != 0) count++;
		}
	}
	fclose(fpin);

	for (int i = 0; i < m; i++) {
		for (int j = 0; j < n; j++) {
			printf("%d ", arr[i][j]);
		}
		printf("\n");
	}

	Term* sparse = (Term*)malloc(sizeof(Term) * (count + 1));
	sparse[0].row = m;
	sparse[0].col = n;
	sparse[0].value = count;

	int current = 1;
	for (int i = 0; i < m; i++) {
		for (int j = 0; j < n; j++) {
			if (arr[i][j] != 0) {
				sparse[current].row = i;
				sparse[current].col = j;
				sparse[current++].value = arr[i][j];
			}
		}
	}

	for (int i = 0; i <= count; i++) {
		printf("%d %d %d\n", sparse[i].row, sparse[i].col, sparse[i].value);
	}

	Term* transposed = (Term*)malloc(sizeof(Term) * (count + 1));
	fastTranspose(sparse, transposed);

	if (fopen_s(&fpout, "out.txt", "w") != 0)return 1;

	fprintf(fpout, "컴퓨터학부 2024017691 김태희\n");
	for (int i = 0; i <= count; i++) {
		fprintf(fpout, "%d %d %d\n", transposed[i].row, transposed[i].col, transposed[i].value);
	}
	fclose(fpout);

	for (int i = 0; i < m; i++) free(arr[i]);
	free(arr);
	free(sparse);
	free(transposed);

	return 0;
}