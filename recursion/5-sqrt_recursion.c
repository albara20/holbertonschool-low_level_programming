#include "main.h"

/**
 * find_root - Searches for an exact square root.
 * @n: The number to evaluate.
 * @low: The lowest candidate.
 * @high: The highest candidate.
 *
 * Return: The exact square root, or -1 if none exists.
 */
static int find_root(int n, int low, int high)
{
	int mid;
	int quotient;

	if (low > high)
		return (-1);

	mid = low + (high - low) / 2;
	quotient = n / mid;

	if (mid == quotient && n % mid == 0)
		return (mid);
	if (mid > quotient)
		return (find_root(n, low, mid - 1));

	return (find_root(n, mid + 1, high));
}

/**
 * _sqrt_recursion - Returns the natural square root of a number.
 * @n: The number to evaluate.
 *
 * Return: The exact square root, or -1 if none exists.
 */
int _sqrt_recursion(int n)
{
	if (n < 0)
		return (-1);
	if (n < 2)
		return (n);

	return (find_root(n, 1, n / 2));
}
