#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

// 학생 정보를 담을 구조체
typedef struct {
	int id;
	char name[100];
} Student;

// 최소 힙 구조체 
Student heap[MAX_SIZE];
int size;
} MinHeap;

// 두 학생의 데이터를 교환하는 함수
void swap(Student* a, Student* b) {
	Student temp = *a;
	*a = *b;
	*b = temp;
}

// 데이터 삽입 함수 (Up-Heap)
void insert(MinHeap* h, int id, char* name) {
	if (h->size >= MAX_SIZE) return;

	int i = h->size;
	h->heap[i].id = id;
	// strcpy_s(대상버퍼, 대상버퍼크기, 원본 문자열)
	strcpy_s(h->heap[i].name, sizeof(h->heap[i].name), name);
	h->size++;

	while (i != 0 && h->heap[i].id < h->heap[(i - 1) / 2].id) {
		swap(&h->heap[i], &h->heap[(i - 1) / 2]);
		i = (i - 1) / 2;
	}
}

// 데이터 삭제 및 반환 함수 (Down-Heap)
Student deleteMin(MinHeap* h) {
	Student root = h->heap[0];

	h->size--;
	h->heap[0] = h->heap[h->size];

	int i = 0;
	while (1) {
		int left = i * 2 + 1;
		int right = i * 2 + 2;
		int smallest = i;

		if (left < h->size && h->heap[left].id < h->heap[smallest].id)
			smallest = left;
		if (right < h->size && h->heap[right].id < h->heap[smallest].id)
			smallest = right;

		if (smallest != i) {
			swap(&h->heap[i], &h->heap[smallest]);
			i = smallest;
		}
		else {
			break;
		}
	}
	return root;
}

int main(void) {
	MinHeap h;
	h.size = 0;

	FILE* fp = NULL;
	// fopen_s는 성공 시 0을 반환함
	if (fopen_s(&fp, "in.txt", "r") != 0) {
		printf("파일을 열 수 없습니다.\n");
		return 1;
	}

	int id;
	char name[100];

	// fscanf_s에서 %s를 쓸 때는 버퍼 크기를 반드시 추가 인자로 줘야 함
	// fscanf_s(파일포인터, 형식, 주소1, 주소2, 버퍼2의크기)
	while (fscanf_s(fp, "%d %s", &id, name, (unsigned int)sizeof(name)) != EOF) {
		insert(&h, id, name);
	}
	fclose(fp);

	printf("컴퓨터학부 2024017691 김태희\n");
	int totalElements = h.size;
	for (int i = 0; i < totalElements; i++) {
		Student s = deleteMin(&h);
		printf("%d %s\n", s.id, s.name);
	}

	return 0;
}

//strcpy_s 사용법 숙지, insert, delete시 최대값 굳이 안찾아도 둘다 비교하고 여기서 i 미리 정해놓고 i가 size보다 큰 동안이라고 하면 더 쉬움
//fscanf_s 문자열 받는방법 숙지
//while(fscanf_s(fp, "%d %s", &id, name, (unsigned int)sizeof(name))!=EOF){}