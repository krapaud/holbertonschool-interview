#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ERROR_CODE 98

/**
 * print_error - Prints an error message and exits the program
 *
 * Return: Nothing
 */
static void print_error(void)
{
	printf("Error\n");
	exit(ERROR_CODE);
}

/**
 * is_number - Checks if a string contains only digits
 * @number: string to check
 *
 * Return: 1 if the string contains only digits, otherwise 0
 */
static int is_number(const char *number)
{
	int i;

	if (number[0] == '\0')
		return (0);
	for (i = 0; number[i] != '\0'; i++)
	{
		if (number[i] < '0' || number[i] > '9')
			return (0);
	}
	return (1);
}

/**
 * multiply - Multiplies two numbers and stores the result
 * @first: first number as a string
 * @second: second number as a string
 * @result: array where the result digits are stored
 * @first_len: length of the first number
 * @second_len: length of the second number
 *
 * Return: Nothing
 */
static void multiply(const char *first, const char *second, int *result,
		     int first_len, int second_len)
{
	int i, j, position;

	for (i = first_len - 1; i >= 0; i--)
	{
		for (j = second_len - 1; j >= 0; j--)
		{
			position = i + j + 1;
			result[position] += (first[i] - '0') * (second[j] - '0');
			result[position - 1] += result[position] / 10;
			result[position] %= 10;
		}
	}
}

/**
 * main - Multiplies two positive numbers passed as arguments
 * @argc: number of command-line arguments
 * @argv: array of command-line arguments
 *
 * Return: 0 on success
 */
int main(int argc, char **argv)
{
	int first_len, second_len, result_len, i, start;
	int *result;

	if (argc != 3 || !is_number(argv[1]) || !is_number(argv[2]))
		print_error();
	first_len = strlen(argv[1]);
	second_len = strlen(argv[2]);
	result_len = first_len + second_len;
	result = calloc(result_len, sizeof(*result));
	if (result == NULL)
		print_error();
	multiply(argv[1], argv[2], result, first_len, second_len);
	start = 0;
	while (start < result_len - 1 && result[start] == 0)
		start++;
	for (i = start; i < result_len; i++)
		printf("%d", result[i]);
	printf("\n");
	free(result);
	return (0);
}
