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

void freeTree(Node* root) {
	if (root != NULL) {
		freeTree(root->left);
		freeTree(root->right);
		free(root);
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