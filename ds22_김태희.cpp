#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
	char key[6];
	int code_val;     // 아스키코드값의 합
	int occupied;     // 데이터 저장 여부 
} HashEntry;

// 키 문자열의 아스키코드값을 합산하는 함수 
int get_code_val(const char* str) {
	int sum = 0;
	for (int i = 0; str[i] != '\0'; i++) {
		sum += (int)str[i];
	}
	return sum;
}

void insert(HashEntry* table, int D, const char* key) {
	int code = get_code_val(key);
	int home = code % D;
	int i = 0;

	while (i < D) {
		int idx = (home + i) % D;
		if (!table[idx].occupied) {
			strcpy_s(table[idx].key, sizeof(table[idx].key), key);
			table[idx].code_val = code;
			table[idx].occupied = 1;
			return;
		}
		i++; // Linear Probing 
	}
}

int search(HashEntry* table, int D, const char* key) {
	int code = get_code_val(key);
	int home = code % D;
	int i = 0;

	while (i < D) {
		int idx = (home + i) % D;
		// 비어있는 슬롯을 만나면 해당 키는 테이블에 존재하지 않는 것
		if (!table[idx].occupied) {
			return -1;
		}
		// 저장된 키와 검색하고자 하는 키가 일치하면 해시 주소(idx) 반환
		if (strcmp(table[idx].key, key) == 0) {
			return idx;
		}
		i++;
	}
	return -1; // 테이블을 전부 순회했으나 찾지 못함
}

int main(void) {
	printf("학부: 컴퓨터학부 학번: 2024017691 이름: 김태희\n");
	int D;
	if (scanf_s("%d", &D) != 1) {
		return 1;
	}

	HashEntry* table = (HashEntry*)calloc(D, sizeof(HashEntry));
	if (table == NULL) {
		return 1;
	}

	FILE* fp_in;
	if (fopen_s(&fp_in, "in.txt", "r") != 0) {
		free(table);
		return 1;
	}

	char temp_key[6];
	while (fscanf_s(fp_in, "%5s", temp_key, (unsigned int)sizeof(temp_key)) != EOF) {//암기 
		insert(table, D, temp_key);
	}
	fclose(fp_in);

	printf("Hash table:\n");
	for (int i = 0; i < D; i++) {
		if (table[i].occupied) {
			printf("%d: %s (%d)\n", i, table[i].key, table[i].code_val);
		}
		else {
			printf("%d:\n", i);
		}
	}
	printf("\n");

	FILE* fp_search;
	if (fopen_s(&fp_search, "search.txt", "r") != 0) {
		free(table);
		return 1;
	}

	char search_key[6];
	while (fscanf_s(fp_search, "%5s", search_key, (unsigned int)sizeof(search_key)) != EOF) {
		int addr = search(table, D, search_key);
		printf("%s: %d\n", search_key, addr);
	}
	fclose(fp_search);
	free(table);
	return 0;
}