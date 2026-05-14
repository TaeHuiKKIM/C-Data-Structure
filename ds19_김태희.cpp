#include <stdio.h>
#include <stdlib.h>

#define MAX_RECORDS 100
#define SWAP(x,y,t) ( (t)=(x), (x)=(y), (y)=(t))

typedef struct {
	int s;
	char c;
}element;

void quickSort(element a[], int left, int right, int key) {
	int i, j;
	element pivot, temp;

	if (left < right) {
		i = left;
		j = right + 1;
		pivot = a[left];

		do {
			if (key == 1) {
				do { i++; } while (i <= right && a[i].s < pivot.s);
				do { j--; } while (j >= left && a[j].s > pivot.s);
			}
			else {
				do { i++; } while (i <= right && a[i].c < pivot.c);
				do { j--; } while (j >= left && a[j].c > pivot.c);
			}

			if (i < j) {
				SWAP(a[i], a[j], temp);
			}
		} while (i < j);

		SWAP(a[left], a[j], temp);
		quickSort(a, left, j - 1, key);
		quickSort(a, j + 1, right, key);
	}
}

void merge(element a[], int left, int mid, int right, int key) {
	int i = left;
	int j = mid + 1;
	int k = left;
	element temp[MAX_RECORDS];
	while (i <= mid && j <= right) {
		int condition = 0;
		if (key == 1) condition = (a[i].s <= a[j].s);
		else condition = (a[i].c <= a[j].c);

		if (condition) {
			temp[k++] = a[i++];
		}
		else {
			temp[k++] = a[j++];
		}
	}
	while (i <= mid)temp[k++] = a[i++];
	while (j <= right)temp[k++] = a[j++];

	for (int l = left; l <= right; l++) {
		a[l] = temp[l];
	}
}

void iterativeMergeSort(element a[], int n, int key) {
	int curr_size;
	int left_start;

	for (curr_size = 1; curr_size <= n - 1; curr_size = 2 * curr_size) {
		for (left_start = 0; left_start < n - 1; left_start += 2 * curr_size) {
			int mid = left_start + curr_size - 1;
			if (mid >= n - 1)continue;
			int right_end = left_start +
				2 * curr_size - 1;
			if (right_end > n - 1) {
				right_end = n - 1;
			}

			merge(a, left_start, mid, right_end, key);
		}
	}
}

void P1() {
	FILE* fp;
	element records[MAX_RECORDS];
	int n = 0;
	int key;

	if (fopen_s(&fp, "in.txt", "r") != 0) return;

	while (fscanf_s(fp, "%d %c", &records[n].s, &records[n].c, 1) != EOF) n++;

	fclose(fp);

	printf("문제 1:\n");
	printf("<scanf_s> ");
	scanf_s("%d", &key);
	quickSort(records, 0, n - 1, key);
	for (int i = 0; i < n; i++) {
		printf("%d %c\n", records[i].s, records[i].c);
	}
	printf("\n");

}
void P2() {
	FILE* fp;
	element records[MAX_RECORDS];
	int n = 0;
	int key;

	if (fopen_s(&fp, "in.txt", "r") != 0) return;

	while (fscanf_s(fp, "%d %c", &records[n].s, &records[n].c, 1) != EOF) n++;

	fclose(fp);
	printf("문제 2:\n");
	printf("<scanf_s> ");
	scanf_s("%d", &key);
	iterativeMergeSort(records, n, key);
	for (int i = 0; i < n; i++) {
		printf("%d %c\n", records[i].s, records[i].c);
	}

}

int main(void) {
	printf("컴퓨터학부 2024017691 김태희\n");
	P1();
	P2();
}