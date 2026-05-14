#include <stdio.h>
#include <string.h>

int countA(char* str) {
	if (*str == '\0') return 0;
	return (*str == 'a') + countA(str + 1);
}

int palinDrome(char* str, int left, int right) {
	if (left >= right) return 1;
	if (str[left] != str[right]) return 0;
	return palinDrome(str, left + 1, right - 1);
}

int main(void) {
	printf("��ǻ���к� 2024017691 ������\n");

	FILE* fp;
	char temp[21];

	if (fopen_s(&fp, "in.txt", "r") != 0) return 1;

	while (fscanf_s(fp, "%s", temp, 21) == 1) {

		int len = (int)strlen(temp);

		printf("%s ", temp);

		printf("%d ", countA(temp));

		if (palinDrome(temp, 0, len - 1)) printf("Yes\n");
		else printf("No\n");
	}
	fclose(fp);
	return 0;
}