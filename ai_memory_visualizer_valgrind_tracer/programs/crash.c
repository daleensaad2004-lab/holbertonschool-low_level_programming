#include <stdio.h>
#include <stdlib.h>

struct node
{
	int value;
	struct node *next;
};

struct node *make_node(int v)
{
	struct node *n = malloc(sizeof(struct node));

	if (n == NULL)
		return (NULL);
	n->value = v;
	n->next = NULL;
	return (n);
}

int main(void)
{
	struct node *head = make_node(1);
	struct node *p = head;

	if (head == NULL)
		return (1);
	printf("first=%d\n", p->value);
	p = p->next;
	printf("second=%d\n", p->value);
	free(head);
	return (0);
}
