#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int countOnes(int n) {
	if (n == 0)return 0;

	return (n % 2) + counterOnes(n / 2);
}

int seqsearch(int* L, int item, int L_size) {
	for (int i = 0; i < L_size; i++) {
		if (L[i] == item) return i;
	}
	return -1;
}

int iter_binsearch(int* L, int item, int L_size) {
	int left = 0;
	int right = L_size - 1;
	int mid;
	while (left <= right) {
		mid = (left + right) / 2;
		if (L[mid] == item) return mid;
		else if (L[mid] < item) left = mid + 1;
		else right = mid - 1;
	}
	return -1;
}

int rec_binsearch(int* L, int item, int left, int right) {
	if (left > right) return -1;
	int mid = (left + right) / 2;
	if (L[mid] == item) return mid;
	else if (L[mid] < item) return rec_binsearch(L, item, mid + 1, right);
	else return rec_binsearch(L, item, left, mid - 1);
}

int main(void) {
	printf("컴퓨터학부 2024017691 김태희\n"); //학부, 학번, 이름 출력

	//단계 1 시작
	FILE* fp;
	int temp, L_size = 0;
	int* L;

	fopen_s(&fp, "in.txt", "r");
	if (fp == NULL) return 1;


	while (fscanf_s(fp, "%d", &temp) == 1) {
		L_size++; //정수의 개수 count
	}

	L = (int*)malloc(sizeof(int) * L_size);
	if (L == NULL) return 1;


	fseek(fp, 0, SEEK_SET); //파일 포인터를 파일의 시작지점으로 이동

	for (int i = 0; i < L_size; i++) {
		if (!feof(fp)) {
			fscanf_s(fp, "%d", &L[i]);
		}
	}
	fclose(fp);

	//단계 2
	int freq = 100000;
	int start, end;

	printf("sequential search:\n");
	start = clock();

	for (int i = 0; i < freq; i++) {
		int res = seqsearch(L, i, L_size);
		if (i < 5) printf("search %d result: %d\n", i, res);
	}
	end = clock();
	printf("computation time: %fms\n\n", 1000 * ((double)end - (double)start) / CLOCKS_PER_SEC);


	printf("iterative binary search:\n");
	start = clock();
	for (int i = 0; i < freq; i++) {
		int res = iter_binsearch(L, i, L_size);
		if (i < 5) printf("search %d result: %d\n", i, res);
	}

	end = clock();
	printf("computation time: %fms\n\n", 1000 * ((double)end - (double)start) / CLOCKS_PER_SEC);


	printf("recursive binary search:\n");
	start = clock();
	for (int i = 0; i < freq; i++) {
		int res = rec_binsearch(L, i, 0, L_size - 1);
		if (i < 5) printf("search %d result: %d\n", i, res);
	}
	end = clock();
	printf("computation time: %fms\n\n", 1000 * ((double)end - (double)start) / CLOCKS_PER_SEC);


	free(L);
	return 0;
}