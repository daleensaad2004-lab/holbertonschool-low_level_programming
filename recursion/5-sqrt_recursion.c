#include "main.h"

/**
 * find_sqrt - Finds the natural square root.
 * @n: Number to check.
 * @low: Lower search bound.
 * @high: Upper search bound.
 *
 * Return: Natural square root or -1.
 */
int find_sqrt(int n, int low, int high)
{
	int mid;

	if (low > high)
		return (-1);

	mid = low + (high - low) / 2;

	if (mid == n / mid && n % mid == 0)
		return (mid);

	if (mid > n / mid)
		return (find_sqrt(n, low, mid - 1));

	return (find_sqrt(n, mid + 1, high));
}

/**
 * _sqrt_recursion - Returns the natural square root.
 * @n: Number to calculate.
 *
 * Return: Natural square root or -1.
 */
int _sqrt_recursion(int n)
{
	if (n < 0)
		return (-1);

	if (n == 0)
		return (0);

	return (find_sqrt(n, 1, n));
}
