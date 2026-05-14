#include <stdio.h>
#include <stdlib.h>
#define MAX_COL 1000
#define TRUE 1
#define FALSE 0

typedef struct {
	int row;
	int col;
	int dir;
}element;

element move[4] = { {0,1},{0 - 1}, {-1,-1}, {-1,1} };

typedef struct {
	int row;
	int col;
	int value;
}term;

typedef struct node{
	int data;
	node* link;
}node;

int binarySearch(int ary[], int item, int left, int right) {
	if (left > right) return -1;
	int mid = (left + right) / 2;
	if (ary[mid] == item) return mid;
	else if (ary[mid] > item)return binarySearch(ary, item, left, mid - 1);
	else return binarySearch(ary, item, mid + 1, right);
}
void P1(){
	int n, k;
	int* ary;
	FILE* fp;
	if (fopen_s(&fp, "in1.txt", "r") != 0) return;
	fscanf_s(fp, "%d", &n);
	ary = (int*)malloc(sizeof(int) * n);
	if (ary == NULL) return;
	for (int i = 0; i < n; i++)
		fscanf_s(fp, "%d", &ary[i]);
	fscanf_s(fp, "%d", &k);
	printf("문제 1: ");
	printf("%d\n", binarySearch(ary, k, 0, n-1));
	free(ary);
	fclose(fp);
}

void fastTranspose(term a[], term b[]) {
	int rowTerms[MAX_COL] = { 0, }, startingPos[MAX_COL] = { 0, };
	int i, j, numCols = a[0].col;
	int numTerms = a[0].value;
	b[0].row = numCols; 
	b[0].col = a[0].row;
	b[0].value = numTerms;
	if (numTerms > 0) {
		for (i = 0; i < numCols; i++)
			rowTerms[i] = 0;
		for (i = 1; i <= numTerms; i++)
			rowTerms[a[i].col]++;
		startingPos[0] = 1;
		for (i = 1; i < numCols; i++)
			startingPos[i] = startingPos[i - 1] + rowTerms[i - 1];
		for (i = 1; i <= numTerms; i++) {
			j = startingPos[a[i].col]++;
			b[j].row = a[i].col;
			b[j].col = a[i].row;
			b[j].value = a[i].value;
		}
	}
}

void P2() {
	int r, c, n;
	FILE* fp;
	if (fopen_s(&fp, "in2.txt", "r") != 0) return;
	fscanf_s(fp, "%d %d %d", &r, &c, &n);
	
	term* a = (term*)malloc(sizeof(term) * (n + 1));
	if (a == NULL) return;
	term* b = (term*)malloc(sizeof(term) * (n + 1));
	if (b == NULL) return;
	a[0].row = r;
	a[0].col = c;
	a[0].value = n;
	for (int i = 1; i <=n; i++) {
		fscanf_s(fp, "%d %d %d", &a[i].row, &a[i].col, &a[i].value);
	}
	fastTranspose(a, b);
	printf("문제 2:\n");
	for (int i = 0; i <=n; i++) {
		printf("%d %d %d\n", b[i].row, b[i].col, b[i].value);
	}
	free(a);
	free(b);
	fclose(fp);
}

//void path(int s, int t, int u, int v) {
//	int i, row, col, next_col, dir, found = FALSE;
//	element position;
//
//	mark[s][t] = 1; 
//	top = 0;
//	stack[0].row = s;
//	stack[0].col = t;
//	stack[0].dir = 0;
//}
void P3() {
	printf("문제 3: 실행되지 않음\n");
}

void P4() {
	int a;
	node* top = NULL;
	FILE* fp;
	if (fopen_s(&fp, "in4.txt", "r") != 0) return;
	while (fscanf_s(fp, "%d", &a) == 1) {
		if(a > 0) {
			if (top == NULL) {
				node* temp = (node*)malloc(sizeof(node));
				temp->data = a;
				temp->link = NULL;
				top = temp;
			}
			else {
				node* temp = (node*)malloc(sizeof(node));
				temp->data = a;
				temp->link = top;
				top = temp;
			}
		}
		else {
			if (top == NULL) return;
			node* temp;
			temp = top;
			top = top->link;
			free(temp);
		}
	}
	printf("문제 4:\n");
	while (top != NULL) {
		printf("%d(%p)\n", top->data, &top->data);
		top = top->link;
	}
	fclose(fp);
	while (top != NULL) {
		node* temp = top;
		top = top->link;
		free(temp);
	}
	
}

void addLast(node** head, int item) {
	node* newNode = (node*)malloc(sizeof(node));
	if (newNode == NULL) return;
	newNode->data = item;
	newNode->link = NULL;
	if (*head==NULL) {
		*head = newNode;
	}else {
		node* temp = *head;
		while (temp->link != NULL)
			temp = temp->link;
		temp->link = newNode;
	}
}
void P5() {
	FILE* fp;
	int n;
	if (fopen_s(&fp, "in5.txt", "r") != 0) return;
	fscanf_s(fp, "%d", &n);
	fclose(fp);
	node* head = NULL;
	addLast(&head, n);
	for (int i = 1; ; i++) {
		addLast(&head, n + 3 * i);
		if (n + 3 * i >= 15) break;
	}
	printf("문제 5:\n(a)\n");
	node* temp = head;
	while (temp != NULL) {
		printf("%d(%p)\n", temp->data, &temp->data);
		temp = temp->link;
	}
	node* del;
	temp = head;
	while (temp->link != NULL) {
		del = temp->link;
		if ((del->data) % n == (n - 1)) {
			temp->link = del->link;
			free(del);
		}
		temp = temp->link;
	}
	printf("(b)\n");
	temp = head;
	while (temp != NULL) {
		printf("%d(%p)\n", temp->data, &temp->data);
		temp = temp->link;
	}

	while (head != NULL) {
		node* temp = head;
		head = head->link;
		free(temp);
	}
}
int main(void) {
	printf("학부: 컴퓨터학부 학번: 2024017691 이름:김태희\n");
	P1();
	P2();
	P3();
	P4();
	P5();
	return 0;
}