#include "lists.h"

/**
 * sum_dlistint - Sums all values in a doubly linked list
 * @head: Pointer to the first node
 *
 * Return: Sum of the values, or zero for an empty list
 */
int sum_dlistint(dlistint_t *head)
{
	int sum = 0;

	while (head != NULL)
	{
		sum += head->n;
		head = head->next;
	}

	return (sum);
}
