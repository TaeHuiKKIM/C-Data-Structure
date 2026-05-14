#include <stdio.h>

typedef struct {
	int row;
	int col;
	int dir;
} element;

typedef struct {
	int vert;
	int horiz;
} offsets;

offsets move[8] = {
	{-1, 0}, {-1, 1}, {0, 1}, {1, 1},
	{1, 0}, {1, -1}, {0, -1}, {-1, -1}
};

int main(void) {
	printf("컴퓨터학부 2024017691 김태희\n");
	FILE* fp;
	FILE* fout;
	int s, t, u, v;
	int maze[7][7];
	int mark[7][7] = { 0 }; // 방문 표시 배열
	element stack[100];     // 경로 저장을 위한 스택
	int top = -1;

	for (int i = 0; i < 7; i++)
		for (int j = 0; j < 7; j++)
			maze[i][j] = 1;

	if (fopen_s(&fp, "in.txt", "r") != 0) return 1;
	for (int i = 1; i < 6; i++) {
		for (int j = 1; j < 6; j++) {
			fscanf_s(fp, "%d", &maze[i][j]);
		}
	}
	fclose(fp);
	scanf_s("%d %d", &s, &t);
	scanf_s("%d %d", &u, &v);

	mark[s][t] = 1;
	top = 0;
	stack[0].row = s; stack[0].col = t; stack[0].dir = 0;

	int row, col, next_row, next_col, dir;
	int found = 0;

	while (top > -1 && !found) {
		element position = stack[top--]; // pop
		row = position.row;
		col = position.col;
		dir = position.dir;

		while (dir < 8 && !found) {
			next_row = row + move[dir].vert;
			next_col = col + move[dir].horiz;

			if (next_row == u && next_col == v) {
				found = 1;
				position.row = row; position.col = col;
				position.dir = ++dir;
				stack[++top] = position;
				element goal = { u, v, 0 };
				stack[++top] = goal;
			}
			else if (!maze[next_row][next_col] && !mark[next_row][next_col]) {
				mark[next_row][next_col] = 1;
				position.row = row; position.col = col; position.dir = ++dir;
				stack[++top] = position;

				row = next_row; col = next_col; dir = 0;
			}
			else {
				dir++;
			}
		}
	}

	if (fopen_s(&fout, "out.txt", "w") != 0) return 1;

	if (found) {
		for (int i = 0; i <= top; i++)
			maze[stack[i].row][stack[i].col] = 'x';


		for (int i = 1; i < 6; i++) {
			for (int j = 1; j < 6; j++) {
				if (maze[i][j] == 'x') fprintf(fout, "x ");
				else fprintf(fout, "%d ", maze[i][j]);
			}
			fprintf(fout, "\n");
		}
	}
	else {
		fprintf(fout, "No path\n");
	}

	fclose(fout);
	return 0;
}