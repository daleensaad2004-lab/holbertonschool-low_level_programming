#include <stdio.h>
#include <stdlib.h>
#include <string.h>

unsigned long fact(int n)
{
	if (n <= 1)
		return (1);
	return (n * fact(n - 1));
}

int main(void)
{
	const char *lit = "hello";
	char *copy = malloc(strlen(lit) + 1);

	if (copy == NULL)
		return (1);
	strcpy(copy, lit);
	printf("fact(4)=%lu\n", fact(4));
	printf("lit=%p copy=%p\n", (const void *)lit, (void *)copy);
	free(copy);
	return (0);
}
