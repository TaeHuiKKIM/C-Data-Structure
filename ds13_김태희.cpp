#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
	int data;
	struct Node* left;
	struct Node* right;
} Node;

Node* createNode(int data) {
	Node* newNode = (Node*)malloc(sizeof(Node));
	if (newNode == NULL) {
		printf("메모리 할당 실패\n");
		exit(1);
	}
	newNode->data = data;
	newNode->left = NULL;
	newNode->right = NULL;
	return newNode;
}

Node* insert(Node* root, int data) {
	if (root == NULL) {
		return createNode(data);
	}

	if (data < root->data) {
		root->left = insert(root->left, data);
	}
	else if (data > root->data) {
		root->right = insert(root->right, data);
	}
	return root;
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

int main(void) {
	Node* root = NULL;
	FILE* inFile = NULL;
	FILE* searchFile = NULL;
	int value;

	printf("컴퓨터학부 2024017691 김태희\n");

	if (fopen_s(&inFile, "in.txt", "r") != 0) {
		return 1;
	}

	while (fscanf_s(inFile, "%d", &value) != EOF) {
		root = insert(root, value);
	}
	fclose(inFile);

	if (fopen_s(&searchFile, "search.txt", "r") != 0) return 1;


	while (fscanf_s(searchFile, "%d", &value) != EOF) {
		int level = searchLevel(root, value, 1);

		if (level == -1) {
			printf("F ");
		}
		else {
			printf("%d ", level);
		}
	}
	printf("\n");

	fclose(searchFile);
	freeTree(root);

	return 0;
}