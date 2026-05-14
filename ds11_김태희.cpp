#include <stdio.h>
#include <stdlib.h>

#define FALSE 0
#define TRUE 1

// 노드 구조체 정의: 인접 리스트의 각 항목을 나타냄
typedef struct node* nodePointer;
typedef struct node {
	int data;           // 연결된 정점의 번호
	nodePointer link;   // 다음 노드를 가리키는 포인터
} node;

int main() {
	FILE* fp;
	// 'in.txt' 파일을 읽기 모드로 열기 (보안 강화된 fopen_s 사용)
	if (fopen_s(&fp, "in.txt", "r") != 0) return 1;

	int n, i, j;
	// 첫 번째 줄에서 정점의 개수 n을 읽음
	if (fscanf_s(fp, "%d", &n) != 1) return 1;

	// out: 방문 여부를 체크하는 배열 (TRUE면 아직 방문 안 함)
	short int* out = (short int*)malloc(sizeof(short int) * n);
	// seq: 인접 리스트의 헤드 포인터 배열
	nodePointer* seq = (nodePointer*)malloc(sizeof(nodePointer) * n);

	// 초기화: 모든 정점을 방문 가능 상태로 두고, 리스트를 비움
	for (i = 0; i < n; i++) {
		out[i] = TRUE;
		seq[i] = NULL;
	}

	// 파일 끝까지 또는 -1이 나올 때까지 간선 정보(i, j)를 읽음
	while (fscanf_s(fp, "%d %d", &i, &j) == 2 && i != -1) {
		// 정점 i의 리스트에 j를 추가 (무방향 그래프이므로 양쪽 추가)
		nodePointer x;
		x = (nodePointer)malloc(sizeof(node));
		x->data = j;
		x->link = seq[i];
		seq[i] = x;

		// 정점 j의 리스트에 i를 추가
		x = (nodePointer)malloc(sizeof(node));
		x->data = i;
		x->link = seq[j];
		seq[j] = x;
	}
	fclose(fp); // 파일 닫기

	printf("컴퓨터학부 2024017691 김태희\n");

	// 1단계: 생성된 인접 리스트를 화면에 출력
	for (i = 0; i < n; i++) {
		printf("%d:", i);
		nodePointer temp = seq[i];
		while (temp) {
			printf(" %d", temp->data);
			temp = temp->link;
		}
		printf("\n");
	}

	// 2단계: 연결 요소(Connected Components) 찾기
	for (i = 0; i < n; i++) {
		// 아직 방문하지 않은 정점을 발견하면 새로운 연결 요소 시작
		if (out[i]) {
			printf("{%d", i);
			out[i] = FALSE; // 방문 표시

			// DFS를 위한 스택 구현
			int stack[100]; // 정점 수가 많을 경우 크기 조절 필요
			int top = -1;
			stack[++top] = i; // 시작 정점을 스택에 삽입

			while (top >= 0) {
				int current = stack[top--]; // 스택에서 하나 꺼냄
				nodePointer temp = seq[current];

				// 현재 정점과 연결된 모든 이웃 확인
				while (temp) {
					int neighbor = temp->data;
					// 이웃을 아직 방문하지 않았다면
					if (out[neighbor]) {
						printf(" %d", neighbor); // 출력
						out[neighbor] = FALSE;   // 방문 표시
						stack[++top] = neighbor; // 스택에 넣어 다음 탐색 대상으로 지정
					}
					temp = temp->link;
				}
			}
			printf("}\n"); // 한 연결 요소 종료
		}
	}

	// 동적 할당 메모리 해제 (실제 운영 코드에서는 리스트 내부 노드들도 free 해주는 것이 좋음)
	free(out);
	free(seq);

	return 0;
}