#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 21 
#define MAX_EDGES (MAX_VERTICES * (MAX_VERTICES - 1)) / 2

typedef struct {
	int u;
	int v;
	int weight;
} Edge;

int main() {
	FILE* file;
	int n;
	Edge edges[MAX_EDGES];
	int edge_count = 0;

	if (fopen_s(&file, "in.txt", "r") != 0) return 1;

	if (fscanf_s(file, "%d", &n) == EOF) {
		fclose(file);
		return 1;
	}

	for (int i = 1; i <= n - 1; i++) {
		for (int j = i + 1; j <= n; j++) {
			int weight;
			fscanf_s(file, "%d", &weight);

			if (weight > 0) {
				edges[edge_count].u = i;
				edges[edge_count].v = j;
				edges[edge_count].weight = weight;
				edge_count++;
			}
		}
	}

	fclose(file);

	for (int i = 1; i < edge_count; i++) {
		Edge key = edges[i];
		int j = i - 1;

		while (j >= 0 && edges[j].weight > key.weight) {
			edges[j + 1] = edges[j];
			j = j - 1;
		}
		edges[j + 1] = key;
	}
	//밀어내기방식 삽입정렬이 가장 깔끔
	//구조체 swap할때 weight만 하지말고 통째로하기

	printf("컴퓨터학부 2024017691 김태희\n");

	for (int i = 0; i < edge_count; i++) {
		printf("%d (%d,%d)\n", edges[i].weight, edges[i].u, edges[i].v);
	}

	return 0;
}