#include <stdio.h>
#include <stdlib.h>
#define SWAP(x,y,z) ((z)=(x), (x)=(y), (y)=(z))
int getHeight(Node* root) {
	if (root == NULL) return 0;
	int left = getHeight(root->leftChild);
	int right = getHeight(root->rightChild);
	if (left > right) return left + 1;
	else return right + 1;
}

void adjust(element a[], int root, int n, int key) {
	element temp = a[root];
	int child = root % 2 + 1;

	while (chil < n) {

	}
}

void quickSort(element a[], int left, int right) {
	int i, j;
	element pivot, temp;
	i = left;
	j = (left + right) / 2;
	pivot = a[left];


	while (i < j) {
		while (a[pivot].data > a[i].data) i++;
		while (a[pivot].data < a[j].data) j--;
		if (i < j) SWAP(a[i], a[j], temp);
	}
	SWAP(a[pivot], a[j], temp);

	quickSort(a, left, j - 1);
	quickSort(a, j + 1, right);
}