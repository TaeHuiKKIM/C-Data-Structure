#include <stdio.h>
#include <stdlib.h>

#define MAX_RECORDS 100
#define SWAP(x,y,t) ( (t)=(x), (x)=(y), (y)=(t)) //암기하기

typedef struct {
	int s;
	char c;
}element;

void quickSort(element a[], int left, int right, int key) {
	int i, j;
	element pivot, temp;

	if (left < right) { //이거 때문에 원소 1개일때는 실행 안함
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
		} while (i < j); //i가 j보다 작을때까지만 swap도하고 진행도 함

		SWAP(a[left], a[j], temp); //j가 같거나 더 작아져야 끝나므로 j위치로 변경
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
		if (key == 1) condition = (a[i].s <= a[j].s); //경우에 따라 뭘 비교할지 고르게하기
		else condition = (a[i].c <= a[j].c);

		if (condition) {
			temp[k++] = a[i++];
		}
		else {
			temp[k++] = a[j++];
		}
	}
	while (i <= mid)temp[k++] = a[i++]; //남은거 전부 정리하는게 중요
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
		}//루트와 더 큰 자식 비교 후 자식이 더 크면 교체 후 하나 더 내려가기
	}
	a[(child - 1) / 2] = temp;
}

void heapSort(element a[], int n, int key) {
	element t;
	// 초기 최대 힙 구성 아래(마지막 + 1 층)에서부터 반복적으로 수행
	for (int i = (n / 2) - 1; i >= 0; i--) {
		adjust(a, i, n, key);
	}
	// 힙 정렬 수행
	for (int i = n - 1; i > 0; i--) {
		SWAP(a[0], a[i], t);
		adjust(a, 0, i, key); //i 줄여가며 하나 뺄때마다 조정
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

	while (fscanf_s(fp, "%d %c", &records[n].s, &records[n].c, 1) != EOF) n++; //문자나 문자열 받을땐 크기 표시 무조건 해야됌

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

//SWAP 암기하기