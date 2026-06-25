#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
	char key[6];
	int code_val;
	struct Node* next;
} Node;

// 키 문자열의 아스키코드값을 합산하는 함수
int get_code_val(const char* str) {
	int sum = 0;
	for (int i = 0; str[i] != '\0'; i++) {
		sum += (int)str[i];
	}
	return sum;
}

// Chaining 기법을 이용한 데이터 삽입 함수
void insert(Node** table, int D, const char* key) {
	int code = get_code_val(key);
	int idx = code % D;

	Node* newNode = (Node*)malloc(sizeof(Node));
	if (newNode == NULL) return;
	strcpy_s(newNode->key, sizeof(newNode->key), key);
	newNode->code_val = code;
	newNode->next = NULL;

	// 해당 버킷이 비어있는 경우
	if (table[idx] == NULL) {
		table[idx] = newNode;
	}
	// 비어있지 않으면 체인의 가장 마지막 노드 뒤에 연결
	else {
		Node* temp = table[idx];
		while (temp->next != NULL) {
			temp = temp->next;
		}
		temp->next = newNode;
	}
}

// Chaining 기법을 이용한 데이터 검색 함수
int search(Node** table, int D, const char* key) {
	int code = get_code_val(key);
	int idx = code % D;

	Node* temp = table[idx];
	while (temp != NULL) {
		if (strcmp(temp->key, key) == 0) {
			return idx;
		}
		temp = temp->next;
	}
	return -1;
}

int main(void) {
	printf("학부: 컴퓨터학부 학번: 2024017691 이름: 김태희\n");

	// 해시 테이블 크기 D 
	int D;
	if (scanf_s("%d", &D) != 1) {
		return 1;
	}

	// 포인터 배열 동적 할당 및 NULL로 초기화
	Node** table = (Node**)calloc(D, sizeof(Node*));
	if (table == NULL) {
		return 1;
	}

	FILE* fp_in;
	if (fopen_s(&fp_in, "in.txt", "r") != 0) {
		free(table);
		return 1;
	}

	char temp_key[6];
	while (fscanf_s(fp_in, "%5s", temp_key, (unsigned int)sizeof(temp_key)) != EOF) {
		insert(table, D, temp_key);
	}
	fclose(fp_in);

	printf("Hash table:\n");
	for (int i = 0; i < D; i++) {
		printf("%d:", i);
		Node* temp = table[i];
		while (temp != NULL) {
			printf(" %s (%d)", temp->key, temp->code_val);
			temp = temp->next;
		}
		printf("\n");
	}
	printf("\n");

	FILE* fp_search;
	if (fopen_s(&fp_search, "search.txt", "r") != 0) {
		for (int i = 0; i < D; i++) {
			Node* temp = table[i];
			while (temp != NULL) {
				Node* nextNode = temp->next;
				free(temp);
				temp = nextNode;
			}
		}
		free(table);
		return 1;
	}

	char search_key[6];
	while (fscanf_s(fp_search, "%5s", search_key, (unsigned int)sizeof(search_key)) != EOF) {
		int addr = search(table, D, search_key);
		printf("%s: %d\n", search_key, addr);
	}
	fclose(fp_search);

	for (int i = 0; i < D; i++) {
		Node* temp = table[i];
		while (temp != NULL) {
			Node* nextNode = temp->next;
			free(temp);
			temp = nextNode;
		}
	}
	free(table);

	return 0;
}