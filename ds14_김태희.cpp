#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
	int data;
	int level;
	struct Node* left;
	struct Node* right;
} Node;

Node* createNode(int data, int level) {
	Node* newNode = (Node*)malloc(sizeof(Node));
	newNode->data = data;
	newNode->level = level;
	newNode->left = NULL;
	newNode->right = NULL;
	return newNode;
}

Node* insert(Node* root, int data, int current_level) {
	if (root == NULL) return createNode(data, current_level);

	if (data < root->data) root->left = insert(root->left, data, current_level + 1);
	else if (data > root->data) root->right = insert(root->right, data, current_level + 1);

	return root;
}

void levelOrderTraversal(Node* root) {
	if (root == NULL) return;

	Node* queue[1000];
	int front = 0, rear = 0;

	queue[rear++] = root;

	while (front < rear) {
		Node* current = queue[front++];
		printf("%d(%d) ", current->data, current->level);

		if (current->left != NULL) queue[rear++] = current->left;
		if (current->right != NULL) queue[rear++] = current->right;
	}
	printf("\n");
}

int searchLevel(Node* root, int target, int level) {
	if (root == NULL) {
		return -1;
	}

	if (root->data == target) {
		return level;
	}
	else if (target < root->data) {
		return searchLevel(root->left, target, level + 1);
	}
	else {
		return searchLevel(root->right, target, level + 1);
	}
}

void freeTree(Node* root) {
	if (root != NULL) {
		freeTree(root->left);
		freeTree(root->right);
		free(root);
	}
}

// 트리의 높이를 반환하는 재귀 함수
int getHeight(Node* root) {
	// 1. Base case: 노드가 없으면(NULL) 높이는 0
	if (root == NULL) {
		return 0;
	}

	// 2. 왼쪽 자식 트리와 오른쪽 자식 트리의 높이를 재귀적으로 계산
	int leftHeight = getHeight(root->left);
	int rightHeight = getHeight(root->right);

	// 3. 둘 중 더 큰 값에 1(현재 노드 자신)을 더해서 반환
	if (leftHeight > rightHeight) {
		return leftHeight + 1;
	}
	else {
		return rightHeight + 1;
	}
}

int main() {
	FILE* file;
	if (fopen_s(&file, "in.txt", "r") != 0) return 1;

	Node* root = NULL;
	int num;

	while (fscanf_s(file, "%d", &num) != EOF) {
		root = insert(root, num, 1);
	}

	fclose(file);

	printf("컴퓨터학부 2024017691 김태희\n");
	levelOrderTraversal(root);

	freeTree(root);

	return 0;
}


//insert, createNode, height, level 출력, postorder 순회 및 메인함수 fopen_s / fscanf_s EOF 양식 공부