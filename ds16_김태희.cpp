#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 21 

typedef struct Node {
	int vertex;
	struct Node* next;
} Node;

Node* adjList[MAX_VERTICES];
int visited[MAX_VERTICES];
int n;

Node* createNode(int v) {
	Node* newNode = (Node*)malloc(sizeof(Node));
	newNode->vertex = v;
	newNode->next = NULL;
	return newNode;
}

void insertSorted(int u, int v) {
	Node* newNode = createNode(v);

	// 리스트가 비어있거나 새로운 노드가 맨 앞에 와야 할 경우
	if (adjList[u] == NULL || adjList[u]->vertex > v) {
		newNode->next = adjList[u];
		adjList[u] = newNode;
	}
	else {
		Node* current = adjList[u];
		// 오름차순 위치 찾기
		while (current->next != NULL && current->next->vertex < v) {
			current = current->next;
		}
		newNode->next = current->next;
		current->next = newNode;
	}
}

void addEdge(int u, int v) {
	insertSorted(u, v);
	insertSorted(v, u);
}

void printGraph() {
	for (int i = 1; i <= n; i++) {
		printf("Vertex %d:", i);
		Node* temp = adjList[i];
		while (temp) {
			printf(" %d", temp->vertex);
			temp = temp->next;
		}
		printf("\n");
	}
}

void DFS(int v) {
	visited[v] = 1;
	printf("%d ", v);

	Node* temp = adjList[v];
	while (temp) {
		int adjV = temp->vertex;
		if (!visited[adjV]) {
			DFS(adjV);
		}
		temp = temp->next;
	}
}

void freeGraph() {
	for (int i = 1; i <= n; i++) {
		Node* temp = adjList[i];
		while (temp) {
			Node* toFree = temp;
			temp = temp->next;
			free(toFree);
		}
		adjList[i] = NULL;
	}
}

int main() {
	FILE* file;
	if (fopen_s(&file, "in.txt", "r") != 0) return 1;

	if (fscanf_s(file, "%d", &n) == EOF) {
		fclose(file);
		return 1;
	}

	for (int i = 1; i <= n; i++) {
		adjList[i] = NULL;
	}

	for (int i = 2; i <= n; i++) {
		for (int j = 1; j < i; j++) {
			int isEdge;
			fscanf_s(file, "%d", &isEdge);
			if (isEdge == 1) {
				addEdge(i, j);
			}
		}
	}

	fclose(file);
	printf("컴퓨터학부 2024017691 김태희\n");
	printGraph();
	int start_vertex;
	while (1) {
		printf("scanf 입력: ");
		scanf_s("%d", &start_vertex);

		if (start_vertex == -1) {
			break;
		}

		for (int i = 1; i <= n; i++) {
			visited[i] = 0;
		}

		DFS(start_vertex);
		printf("\n");
	}
	//DFS를 활용한 connected components 개수 찾기
	for (int i = 1; i <= n; i++) {
		visited[i] = 0;
	}
	int connected_components = 0;
	for (int i = 1; i <= n; i++) {
		if (!visited[i]) {
			DFS(i);
			connected_components++;
		}
	}
	printf("연결 요소 개수: %d", connected_components);
	freeGraph();

	return 0;
}


//피라미드 형태 scanf_s 이중포문 요령
//free할때 다시 NULL 넣어주는것
//dfs 연결리스트 구현방법