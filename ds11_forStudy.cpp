#include <stdio.h>
#include <stdlib.h>

#define FALSE 0
#define TRUE 1

// 노드 구조체: 데이터 저장용이자 탐색 중에는 스택용으로 변신함
typedef struct node* nodePointer;
typedef struct node {
	int data;           // 연결된 정점 번호
	nodePointer link;   // 다음 노드를 가리키는 포인터
} node;

int main() {
	int n = 10; // 정점이 10개라고 가정
	nodePointer seq[10];   // 인접 리스트의 헤드 배열
	short int out[10];     // 방문 여부 (TRUE: 미방문, FALSE: 방문)

	/* (생략) 여기서 데이터를 읽어 인접 리스트 seq를 생성했다고 가정함 */
	/* 초기화: 모든 정점을 미방문(TRUE) 상태로 설정 */
	for (int i = 0; i < n; i++) out[i] = TRUE;

	// --- 여기서부터 이미지 속 코드 (Program 4.22) 시작 ---

	for (int i = 0; i < n; i++) {
		if (out[i]) {  // 1. 아직 처리되지 않은 새로운 그룹(클래스)을 발견하면
			printf("\nNew class: %5d", i);
			out[i] = FALSE;       // 현재 정점 i를 방문 처리
			nodePointer x = seq[i]; // x는 현재 정점 i에 매달린 친구들의 리스트
			nodePointer top = NULL; // top은 '나중에 돌아올 길'을 저장할 스택의 입구

			for (;;) { // 2. 현재 그룹의 모든 연결된 정점을 다 찾을 때까지 무한 루프
				while (x) { // 3. 현재 정점과 연결된 리스트(실타래)를 따라감
					int j = x->data;
					if (out[j]) { // 4. 만약 연결된 j가 처음 보는 정점이라면
						printf("%5d", j);
						out[j] = FALSE; // j도 방문 처리

						/* [핵심: 스택 Push 기법]
						   별도의 배열을 쓰지 않고, 현재 노드(x)를 스택 저장소로 씀 */
						nodePointer y = x->link; // (1) 다음 노드를 잠시 y에 보관
						x->link = top;           // (2) 현재 노드 x의 방향을 스택 입구(top)로 꺾음
						top = x;                 // (3) 스택 입구(top)를 현재 노드 x로 바꿈
						x = y;                   // (4) 아까 보관한 y로 이동해서 계속 탐색
					}
					else {
						// 이미 가본 정점이라면 그냥 다음 노드로 이동
						x = x->link;
					}
				} // [while 끝] 현재 줄기에서 더 이상 갈 곳이 없음

				// 5. 더 이상 갈 곳이 없을 때, '나중에 가려고 주머니(스택)에 넣어둔 곳'이 있는지 확인
				if (!top) break; // 스택이 비었으면 이 그룹(클래스) 탐색 완료!

				/* [핵심: 스택 Pop 기법]
				   주머니(top)에서 노드를 하나 꺼내어 그 정점의 리스트를 새로 뒤짐 */
				x = seq[top->data]; // 스택 맨 위 노드에 기록된 정점의 리스트를 x로 가져옴
				top = top->link;    // 스택 입구를 다음 노드로 옮김 (하나 꺼내기)
			} // [for(;;) 끝]
		}
	}
	return 0;
}

//발견하면 일단 출력하고 다음 가리키게하고 스택에 넣기 + 스택빼고 스택가서 또 탐색 dfs 라고 생각하기