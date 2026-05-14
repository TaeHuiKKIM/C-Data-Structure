#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int fib(int n) {
	if (n == 0) return 0;
	else if (n == 1) return 1;
	else return fib(n - 1) + fib(n - 2);
}

int main(void) {
	printf("컴퓨터학부 2024017691 김태희\n");

	int n;

	while (1) {
		clock_t start, finish;
		double elapsed;

		scanf_s("%d", &n);
		if (n == -1) break;
		if (n > 45 || n < 0) return 1;
		int* ary = (int*)malloc(sizeof(int) * (n + 1));
		if (ary == NULL) return 1; //메모리 할당 실패시 종료

		start = clock();
		ary[0] = 0;
		if (n > 0) ary[1] = 1;
		for (int i = 2; i <= n; i++) {
			ary[i] = ary[i - 1] + ary[i - 2];
		}
		printf("Iterative: %d", ary[n]);
		finish = clock();
		elapsed = ((double)(finish)-(double)(start)) / CLOCKS_PER_SEC;
		printf("(%.0fms)\n", elapsed * 1000.0);
		free(ary);

		start = clock();
		printf("Recursive: %d", fib(n));
		finish = clock();
		elapsed = ((double)(finish)-(double)(start)) / CLOCKS_PER_SEC;
		printf("(%.0fms)\n", elapsed * 1000.0);

	}
	return 0;
}