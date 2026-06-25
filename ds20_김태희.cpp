#include <stdio.h>
#include <stdlib.h>

#define MAX_RECORDS 100
#define SWAP(x, y, t) ((t) = (x), (x) = (y), (y) = (t))

typedef struct {
	int s;
	char c;
} element;

void merge(element a[], int left, int mid, int right, int key) {
	int i = left, j = mid + 1, k = left;
	static element temp[MAX_RECORDS];

	while (i <= mid && j <= right) {
		int condition = 0;
		if (key == 1) condition = (a[i].s <= a[j].s);
		else condition = (a[i].c <= a[j].c);

		if (condition) temp[k++] = a[i++];
		else temp[k++] = a[j++];
	}
	while (i <= mid) temp[k++] = a[i++];
	while (j <= right) temp[k++] = a[j++];

	for (int l = left; l <= right; l++) {
		a[l] = temp[l];
	}
}

void recursiveMergeSort(element a[], int left, int right, int key) {
	if (left < right) {
		int mid = (left + right) / 2;
		recursiveMergeSort(a, left, mid, key);
		recursiveMergeSort(a, mid + 1, right, key);
		merge(a, left, mid, right, key);
	}
}

void adjust(element a[], int root, int n, int key) {
	element temp = a[root];
	int child = 2 * root + 1;
	while (child < n) {
		if (child < n - 1) {
			int cmp;
			if (key == 1) cmp = (a[child].s < a[child + 1].s);
			else cmp = (a[child].c < a[child + 1].c);
			if (cmp) child++; // 더 큰 자식 선택
		}

		int cmp_root;
		if (key == 1) cmp_root = (temp.s >= a[child].s);
		else cmp_root = (temp.c >= a[child].c);

		if (cmp_root) break;
		else {
			a[(child - 1) / 2] = a[child];
			child = 2 * child + 1;
		}
	}
	a[(child - 1) / 2] = temp;
}

void heapSort(element a[], int n, int key) {
	element t;
	// 초기 최대 힙 구성
	for (int i = (n / 2) - 1; i >= 0; i--) {
		adjust(a, i, n, key);
	}
	// 힙 정렬 수행
	for (int i = n - 1; i > 0; i--) {
		SWAP(a[0], a[i], t);
		adjust(a, 0, i, key);
	}
}

void P1() {
	FILE* fp;
	element records[MAX_RECORDS];
	int n = 0, key;

	if (fopen_s(&fp, "in.txt", "r") != 0) return;
	while (fscanf_s(fp, "%d %c", &records[n].s, &records[n].c, 1) != EOF) n++; //시험 전 암기
	fclose(fp);
	printf("문제 1:\n");
	printf("<scanf_s> ");
	if (scanf_s("%d", &key) != 1) return;

	recursiveMergeSort(records, 0, n - 1, key);

	for (int i = 0; i < n; i++) {
		printf("%d %c\n", records[i].s, records[i].c);
	}
	printf("\n");
}

void P2() {
	FILE* fp;
	element records[MAX_RECORDS];
	int n = 0, key;

	if (fopen_s(&fp, "in.txt", "r") != 0) return;
	while (fscanf_s(fp, "%d %c", &records[n].s, &records[n].c, 1) != EOF) n++;
	fclose(fp);

	printf("문제 2:\n");
	printf("<scanf_s> ");
	if (scanf_s("%d", &key) != 1) return;

	heapSort(records, n, key);

	for (int i = 0; i < n; i++) {
		printf("%d %c\n", records[i].s, records[i].c);
	}
	printf("\n");
}

int main(void) {
	printf("컴퓨터학부 2024017691 김태희\n");

	P1();
	P2();

	return 0;
}