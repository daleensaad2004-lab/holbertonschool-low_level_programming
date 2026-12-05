#include <stdio.h>
#include <stdlib.h>

int *make_array(int n)
{
	int *arr = malloc(n * sizeof(int));
	int i;

	if (arr == NULL)
		return (NULL);
	for (i = 0; i < n; i++)
		arr[i] = i * 10;
	return (arr);
}

int main(void)
{
	int *a = make_array(3);
	int *b = a;
	int local = 5;
	int *c = &local;

	if (a == NULL)
		return (1);
	printf("a=%p b=%p c=%p\n", (void *)a, (void *)b, (void *)c);
	b[1] = 99;
	printf("a[1]=%d\n", a[1]);
	free(a);
	a = NULL;
	printf("local=%d *c=%d\n", local, *c);
	return (0);
}
