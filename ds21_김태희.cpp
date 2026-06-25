#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 105
#define BUCKETS 16 // 16진수이므로 16개

typedef struct {
	char str[5];
} HexString;

typedef struct {
	int data[MAX_RECORDS];
	int front;
	int rear;
} Queue;

void init_queue(Queue* q) {
	q->front = 0;
	q->rear = 0;
}

int is_empty(Queue* q) {
	return q->front == q->rear;
}

void enqueue(Queue* q, int val) {
	q->data[q->rear] = val;
	q->rear = (q->rear + 1) % MAX_RECORDS;
}

int dequeue(Queue* q) {
	int val = q->data[q->front];
	q->front = (q->front + 1) % MAX_RECORDS;
	return val;
}

int get_hex_val(char c) {
	if (c >= '0' && c <= '9') {
		return c - '0';
	}
	else if (c >= 'A' && c <= 'F') {
		return c - 'A' + 10;
	}
	else if (c >= 'a' && c <= 'f') {
		return c - 'a' + 10;
	}
	return 0;
}//16진수 변환 코드

void radixSort(HexString a[], int n) {
	// 16진수(0~F) 자릿수 값에 대응하는 16개의 버킷(큐) 선언
	Queue queues[BUCKETS];
	// 각 자릿수 정렬 단계가 끝날 때마다 임시로 데이터를 정렬해서 저장할 배열
	HexString temp[MAX_RECORDS];

	/*
	  [외측 루프] 최하위 자릿수(LSD)부터 최상위 자릿수(MSD)까지 정렬 진행
	  d = 3 : 4번째 자리 문자 (가장 오른쪽 자릿수)
	  d = 2 : 3번째 자리 문자
	  d = 1 : 2번째 자리 문자
	  d = 0 : 1번째 자리 문자 (가장 왼쪽 자릿수)
	*/
	for (int d = 3; d >= 0; d--) {

		// 1. [큐 초기화 단계] 
		// 각 자릿수 정렬을 새로 시작할 때마다 16개의 버킷(큐)을 모두 비워줍니다.
		for (int i = 0; i < BUCKETS; i++) {
			init_queue(&queues[i]);
		}

		// 2. [분배(Distribution) 단계]
		// 현재 가리키고 있는 자릿수(d)의 문자를 기준으로 버킷에 데이터를 분배합니다.
		for (int i = 0; i < n; i++) {
			// a[i] 문자열의 d번째 자리 문자(예: 'A', '3')를 0~15 사이의 정수 인덱스로 변환합니다.
			int val = get_hex_val(a[i].str[d]); //문자열에서 뒷자리부터 뺄때는 배열로 접근하면 편함

			// 해당 문자 값에 대응하는 큐(버킷)에 문자열 자체가 아닌, 원본 배열의 '인덱스 i'를 넣어줍니다.
			// (인덱스만 관리하면 메모리 복사 연산을 줄여 효율적입니다)
			enqueue(&queues[val], i);
		}

		// 3. [수집(Collection) 단계]
		// 16개의 버킷(0번부터 15번 큐까지)을 차례대로 돌면서 데이터를 꺼내 임시 배열 temp에 순서대로 누적합니다.
		int idx = 0;
		for (int b = 0; b < BUCKETS; b++) {
			// 현재 버킷(queues[b])이 텅 빌 때까지 데이터를 꺼냅니다.
			while (!is_empty(&queues[b])) {
				// FIFO(선입선출) 원칙에 따라 먼저 들어간 데이터의 인덱스(item_idx)가 먼저 나옵니다.
				// 이 부분 덕분에 정렬의 "안정성(Stability, 중복 키 값의 기존 순서 유지)"이 유지됩니다.
				int item_idx = dequeue(&queues[b]);

				// 꺼낸 인덱스에 해당하는 원본 문자열을 임시 배열 temp에 순차적으로 채웁니다.
				temp[idx++] = a[item_idx];
			}
		}

		// 4. [상태 복사 단계]
		// 임시 배열 temp에 정렬된 데이터들을 다시 원본 배열 a로 복사해옵니다.
		// 이 상태에서 다음 자릿수(d - 1) 정렬 루프로 넘어가게 됩니다.
		for (int i = 0; i < n; i++) {
			a[i] = temp[i];
		}
	}
}

int main(void) {
	FILE* fp;
	HexString records[MAX_RECORDS];
	int n = 0;

	if (fopen_s(&fp, "in.txt", "r") != 0)return 1;

	while (fscanf_s(fp, "%4s", records[n].str, (unsigned int)sizeof(records[n].str)) != EOF) {
		n++;
		if (n >= MAX_RECORDS) break;
	}
	fclose(fp);

	printf("학부: 컴퓨터학부 학번: 2024017691 이름: 김태희\n");

	radixSort(records, n);

	for (int i = 0; i < n; i++) {
		printf("%s\n", records[i].str);
	}

	return 0;
}