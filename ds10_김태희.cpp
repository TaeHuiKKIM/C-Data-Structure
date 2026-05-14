#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
	int coef;
	int expon;
	struct Node* link;
}Node;

void insertNode(Node** head, Node** tail, int coef, int expon) {
	Node* newNode = (Node*)malloc(sizeof(Node)); //암기
	newNode->coef = coef;
	newNode->expon = expon;
	newNode->link = NULL;

	if (*head == NULL) {
		*head = *tail = newNode;
	}
	else {
		(*tail)->link = newNode;
		*tail = newNode;
	}
}

int count(Node* head) {
	Node* p = head;
	int count = 0;
	while (p != NULL) {
		count++;
		p = p->link;
	}
	return count;
}

void printList(Node* head) {
	printf("%d", count(head));
	Node* p = head;
	while (p != NULL) {
		printf(" %d %d", p->coef, p->expon);
		p = p->link;
	}
}

void freeList(Node* head) {
	Node* p;
	while (head != NULL) {
		p = head;
		head = head->link;
		free(p);
	}
}

int compare(int a, int b) {
	if (a == b) return 0;
	if (a > b) return 1;
	return -1;
}

void polynomial(Node* a, Node* b) {
	Node* headC = NULL, * tailC = NULL;
	Node* A = a;
	Node* B = b;
	int sum;
	while (A && B) {
		switch (compare(A->expon, B->expon)) {
		case -1:
			insertNode(&headC, &tailC, B->coef, B->expon);
			B = B->link;
			break;
		case 0:
			sum = A->coef + B->coef;
			if (sum) insertNode(&headC, &tailC, sum, A->expon);
			A = A->link;
			B = B->link;
			break;
		case 1:
			insertNode(&headC, &tailC, A->coef, A->expon);
			A = A->link;
			break;
		}
	}
	while (A) {
		insertNode(&headC, &tailC, A->coef, A->expon);
		A = A->link;
	}
	while (B) {
		insertNode(&headC, &tailC, B->coef, B->expon);
		B = B->link;
	}
	printList(headC);
	freeList(headC);
}

int main(void) {
	printf("컴퓨터학부 2024017691 김태희\n");

	Node* headA = NULL, * tailA = NULL;
	Node* headB = NULL, * tailB = NULL;
	int coef, expon, countA, countB;
	FILE* fa, * fb;

	if (fopen_s(&fa, "a.txt", "r") != 0) return 1;
	if (fopen_s(&fb, "b.txt", "r") != 0) return 1;

	fscanf_s(fa, "%d", &countA);
	for (int i = 0; i < countA; i++) {
		fscanf_s(fa, "%d %d", &coef, &expon);
		insertNode(&headA, &tailA, coef, expon);
	}

	fscanf_s(fb, "%d", &countB);
	for (int i = 0; i < countB; i++) {
		fscanf_s(fb, "%d %d", &coef, &expon);
		insertNode(&headB, &tailB, coef, expon);
	}

	polynomial(headA, headB);

	freeList(headA);
	freeList(headB);
	fclose(fa);
	fclose(fb);

	return 0;
}