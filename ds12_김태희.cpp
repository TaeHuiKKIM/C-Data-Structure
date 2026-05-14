#include <stdio.h>
#include <stdlib.h>

typedef struct node* treePointer;

typedef struct node {
	int data;
	treePointer leftChild, rightChild;
}node;

void recur(node* head, int k) {
	head->data = k;
	head->leftChild = NULL;
	head->rightChild = NULL;

	if (k > 5) return;

	head->leftChild = (node*)malloc(sizeof(node));
	recur(head->leftChild, k * 2);

	head->rightChild = (node*)malloc(sizeof(node));
	recur(head->rightChild, k + 2);
}

void inorder(node* head) {
	if (head == NULL || head->data == 0) return;

	inorder(head->leftChild);
	printf("%d ", head->data);
	inorder(head->rightChild);
}

void inorder2(node* head) {
	if (head == NULL || head->data == 0) return;

	inorder2(head->leftChild);
	if (head->leftChild == NULL && head->rightChild == NULL)
		printf("%d ", head->data);
	inorder2(head->rightChild);
}

void freeTree(node* head) {
	if (head == NULL) return;
	free(head->leftChild);
	free(head->rightChild);
	free(head);
}

void P1() {
	int n;
	node* head;
	printf("문제 1:\n");
	printf("scanf_s 입력: ");
	scanf_s("%d", &n);
	head = (node*)malloc(sizeof(node));
	recur(head, n);
	inorder(head);
	freeTree(head);
}

void P2() {
	int n;
	node* head;
	printf("\n문제 2:\n");
	printf("scanf_s 입력: ");
	scanf_s("%d", &n);
	head = (node*)malloc(sizeof(node));
	recur(head, n);
	inorder2(head);
	freeTree(head);
}

void main() {
	printf("컴퓨터학부 2024017691 김태희\n");
	P1();
	P2();
}