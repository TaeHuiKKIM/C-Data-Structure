#include <stdio.h>
#include <stdlib.h>

int main(void) {
	printf("컴퓨터학부 2024017691 김태희\n");

	FILE* fp;
	int n;

	if (fopen_s(&fp, "in.txt", "r") != 0) return 1; //파일 열기 실패시 종료
	fscanf_s(fp, "%d", &n);

	printf("단계 3: %d\n", n);

	int* L = (int*)malloc(n * sizeof(int));
	if (L == NULL) return 1; //메모리 할당 실패시 종료
	printf("단계 6: ");
	for (int i = 0; i < n; i++) {
		fscanf_s(fp, "%d", &L[i]);
		printf("%d ", L[i]);
	}
	printf("\n");
	fclose(fp);
	int min = L[0], max = L[0];

	for (int i = 0; i < n; i++) {
		if (L[i] < min) { //순차탐색으로 최소값 구하기
			min = L[i];
		}
		if (L[i] > max) {
			max = L[i]; //최대값은 나중에 단계 9에서 사용
		}
	}
	printf("단계 7: %d\n", min);
	int nextMin = -1;
	for (int i = 0; i < n; i++) {
		if (L[i] > min) {
			if (nextMin == -1 || L[i] < nextMin) { //최소값보다 크면서 현재보다 작으면 넣기
				nextMin = L[i];
			}
		}
	}
	if (nextMin != -1) {
		printf("단계 8: %d\n", nextMin);
	}
	else {
		printf("단계 8: 최소값보다 큰 수들 중 가장 작은 수는 존재하지 않습니다.\n");
	}

	printf("단계 9: ");
	int* freq = (int*)calloc((max + 1), sizeof(int)); //0으로 자동 초기화
	if (freq == NULL) return 1; //메모리 할당 실패시 종료
	int flag = 0;

	for (int i = 0; i < n; i++) {
		freq[L[i]]++;
	}

	for (int i = 0; i <= max; i++) { //max 까지의 배열 만들고 나올때마다 늘려서 쭉 출력
		if (freq[i] > 1) {
			printf("%d ", i);
			flag = 1;
		}
	}
	if (!flag) {
		printf("중복 없음");
	}
	printf("\n");

	free(L);
	free(freq);

	return 0;
}