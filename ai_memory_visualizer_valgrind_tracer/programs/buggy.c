#include <stdio.h>
#include <stdlib.h>

int main(void)
{
	int *arr = malloc(3 * sizeof(int));
	int *lost = malloc(20);
	int *freed = malloc(sizeof(int));
	int x;

	arr[3] = 7;
	*freed = 1;
	free(freed);
	printf("%d\n", *freed);
	if (x > 0)
		printf("positive\n");
	lost = NULL;
	free(arr);
	return (0);
}
