#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
	int data;
	struct Node* link;
}Node;

void printList(Node* head) {
	Node* p = head;
	while (p != NULL) {
		printf("%d (%llu)\n", p->data, p);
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

void P1() {
	FILE* fp;
	if (fopen_s(&fp, "in.txt", "r") != 0) return 1;

	Node* head = NULL, * tail = NULL;
	int x;

	while (fscanf_s(fp, "%d", &x) != EOF) {
		Node* newNode = (Node*)malloc(sizeof(Node));
		newNode->data = x;
		newNode->link = NULL;

		if (head == NULL) {
			head = tail = newNode;
		}
		else {
			tail->link = newNode;
			tail = newNode;
		}
	}

	printf("문제 1:\n");
	printList(head);

	freeList(head);
	fclose(fp);
}

void P2() {
	FILE* fp;
	if (fopen_s(&fp, "in.txt", "r") != 0) return 1;


	Node* head = NULL;
	int x;

	while (fscanf_s(fp, "%d", &x) != EOF) {
		Node* newNode = (Node*)malloc(sizeof(Node));
		newNode->data = x;

		newNode->link = head;
		head = newNode;
	}

	printf("\n문제 2:\n");
	printList(head);

	freeList(head);
	fclose(fp);
}

void P3() {
	FILE* fp = fopen("in.txt", "r");
	if (!fp) return;

	Node* head = NULL, * tail = NULL;
	int x;

	while (fscanf_s(fp, "%d", &x) != EOF) {
		Node* newNode = (Node*)malloc(sizeof(Node));
		newNode->data = x;
		newNode->link = NULL;

		if (x % 2 == 0) { //짝수 앞
			newNode->link = head;
			head = newNode;
			if (tail == NULL) tail = newNode;
		}
		else { //홀수 뒤
			if (head == NULL) {
				head = tail = newNode;
			}
			else {
				tail->link = newNode;
				tail = newNode;
			}
		}
	}

	printf("\n문제 3:\n");
	printList(head);

	freeList(head);
	fclose(fp);
}

void main() {
	printf("컴퓨터학부 2024017691 김태희\n");

	P1();
	P2();
	P3();
}