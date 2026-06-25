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

int queue[MAX_VERTICES];
int front = 0, rear = 0;

void initQueue() {
	front = 0;
	rear = 0;
}

void enqueue(int v) {
	queue[rear++] = v;
}

int dequeue() {
	return queue[front++];
}

int isQueueEmpty() {
	return front == rear;
}

Node* createNode(int v) {
	Node* newNode = (Node*)malloc(sizeof(Node));
	newNode->vertex = v;
	newNode->next = NULL;
	return newNode;
}

void insertSorted(int u, int v) {
	Node* newNode = createNode(v);

	if (adjList[u] == NULL || adjList[u]->vertex > v) {
		newNode->next = adjList[u];
		adjList[u] = newNode;
	}
	else {
		Node* current = adjList[u];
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

void BFS(int start_vertex, int print_flag) {
	initQueue();
	visited[start_vertex] = 1;
	enqueue(start_vertex);

	while (!isQueueEmpty()) {
		int v = dequeue();
		if (print_flag) {
			printf("%d ", v);
		}

		Node* temp = adjList[v];
		while (temp) {
			int adjV = temp->vertex;
			if (!visited[adjV]) {
				visited[adjV] = 1;
				enqueue(adjV);
			}
			temp = temp->next;
		}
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
				addEdge(i, j); //이게 엄청 똑똑한 로직
			}
		}
	}

	fclose(file);

	printf("컴퓨터학부 2024017691 김태희\n");

	printf("문제 1:\n");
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

		BFS(start_vertex, 1);
		printf("\n");
	}

	printf("문제 2:\n");
	for (int i = 1; i <= n; i++) {
		visited[i] = 0;
	}

	int connected_components = 0;
	for (int i = 1; i <= n; i++) {
		if (!visited[i]) {
			BFS(i, 0);//dfs 활용해도 똑같이 가능
			connected_components++;
		}
	}
	printf("connected component : %d개\n", connected_components);

	freeGraph();

	return 0;
}

//이중 포문 후 addEdge(i,j) i를 2에서 시작해서 별다른 로직없이 바로 입력
//문제 해결 후엔 visited 초기화시켜주는거 잊지말기