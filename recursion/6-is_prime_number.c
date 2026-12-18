#include "main.h"

/**
 * check_prime_divisor - Checks odd divisors recursively.
 * @n: The number to test.
 * @divisor: The current odd divisor.
 *
 * Return: 1 if n is prime, otherwise 0.
 */
int check_prime_divisor(int n, int divisor)
{
	if (divisor > n / divisor)
		return (1);
	if (n % divisor == 0)
		return (0);

	return (check_prime_divisor(n, divisor + 2));
}

/**
 * is_prime_number - Checks whether an integer is prime.
 * @n: The number to test.
 *
 * Return: 1 if n is prime, otherwise 0.
 */
int is_prime_number(int n)
{
	if (n < 2)
		return (0);
	if (n == 2)
		return (1);
	if (n % 2 == 0)
		return (0);

	return (check_prime_divisor(n, 3));
}
