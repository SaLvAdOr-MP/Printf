#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#ifdef REAL
# define ft_printf printf
#else
# include "ft_printf.h"
#endif

#define T(...) do { int r_ = ft_printf(__VA_ARGS__); printf("|[%d]\n", r_); } while (0)

int	main(void)
{
	const char	*empty;
	char		*s_null;
	char		big[3001];
	int			i;

	setbuf(stdout, NULL);
	empty = "";
	s_null = NULL;
	memset(big, 'a', 3000);
	big[3000] = '\0';

	/* no conversions */
	T(empty);
	T("plain text");
	T("tab\there\n");

	/* %c */
	T("[%c]", 'A');
	T("[%c%c%c]", 'a', 'b', 'c');
	T("[%c]", 0);
	T("[%c|%c|%c]", 256 + 65, 255, -1);

	/* %s */
	T("[%s]", "hello");
	T("[%s][%s]", "", "x");
	T("[%s]", s_null);
	T("%s%s%s", "a", "b", "c");
	T("[%s]", "100%");
	T("[%s]", "%d %s %%");
	T("[%s]", big);

	/* %d / %i */
	T("%d|%i", 0, 0);
	T("%d|%i", 1, -1);
	T("%d|%d|%d|%d", 9, 10, -9, -10);
	T("%d|%d|%d", 99, 100, 101);
	T("%d|%d", 1000000, -1000000);
	T("%d|%d|%d", INT_MAX, INT_MIN, INT_MIN + 1);
	T("%d%d%d", 1, -2, 3);

	/* %u */
	T("%u|%u|%u", 0, 1, 10);
	T("%u|%u", 99, 100);
	T("%u|%u|%u", INT_MAX, (unsigned int)INT_MAX + 1, UINT_MAX);
	T("%u|%u", -1, INT_MIN);

	/* %x / %X */
	T("%x|%x|%x|%x|%x", 0, 1, 9, 10, 15);
	T("%x|%x|%x|%x", 16, 17, 255, 256);
	T("%x|%x|%x", 4095, 4096, 65536);
	T("%x|%x|%x|%x", INT_MAX, INT_MIN, -1, UINT_MAX);
	T("%x|%X", 0xabcdef, 0xabcdef);
	T("%X|%X|%X", 0, 255, 0xdeadbeef);

	/* %p (fixed values, so addresses don't change between runs) */
	T("%p|%p|%p", (void *)0, (void *)1, (void *)15);
	T("%p|%p", (void *)16, (void *)0x1234abcd);
	T("%p|%p|%p", (void *)LONG_MAX, (void *)LONG_MIN, (void *)-1);

	/* %% */
	T("%%");
	T("%%%%");
	T("%%%%%%");
	T("%%d");
	T("%%%d", 5);
	T("%d%%", 5);
	T("100%%|%%|%%");
	T("%%c%c", 'x');

	/* mixed, and more than 6 arguments (some go through the stack) */
	T("%c %s %d %i %u %x %X %p %%", 'a', "str", -1, 2, 3, 255, 255, (void *)0x1234);
	T("%d %d %d %d %d %d %d %d %d %d %d %d", 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12);
	T("%s %s %s %s %s %s %s %s", "1", "2", "3", "4", "5", "6", "7", "8");
	T("%x %d %s %u %c %i", 255, -255, "mid", 255u, 'z', -7);

	/* sweeps across digit boundaries */
	i = -1100;
	while (i <= 1100)
	{
		T("%d|%i|%u|%x|%X", i, i, i, i, i);
		i += 7;
	}
	i = 1;
	while (i < 1000000000)
	{
		T("%d|%d|%x", i, i - 1, i);
		i *= 10;
	}
	return (0);
}