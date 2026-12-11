#include "../tester.h"
#include <string.h>

/* strnstr is not in glibc, so the expected values are fixed */
int	main(void)
{
	struct { const char *big; const char *little; size_t len; int exp; const char *desc; } t[] = {
		{"abcdefgh", "cde", 8, 2, "found in the middle"},
		{"abcdefgh", "abc", 8, 0, "found at the start"},
		{"abcdefgh", "fgh", 8, 5, "found at the end"},
		{"abcdefgh", "xyz", 8, -1, "not found"},
		{"abcdefgh", "", 8, 0, "empty little returns big"},
		{"", "", 0, 0, "both empty"},
		{"", "a", 5, -1, "empty big"},
		{"aaxx", "xx", 4, 2, "len exactly covers little"},
		{"aaxx", "xx", 3, -1, "len cuts little"},
		{"abdefgh", "abc", 2, -1, "len shorter than little"},
		{"aaab", "aab", 4, 1, "partial match first"},
		{"abc", "abcd", 10, -1, "little longer than big"},
		{"abcdefgh", "cde", 0, -1, "len = 0"},
		{"ab\0cd", "cd", 10, -1, "stops at \\0 in big"},
	};
	char	*got;
	int		i;

	t_start("ft_strnstr", ARRAY_LEN(t));
	for (i = 0; i < ARRAY_LEN(t); i++)
	{
		t_case(t[i].desc, "big=%s, little=%s, len=%zu",
			fmt_str(t[i].big), fmt_str(t[i].little), t[i].len);
		got = ft_strnstr(t[i].big, t[i].little, t[i].len);
		if (t[i].exp < 0)
			t_check(got == NULL, "NULL", fmt_ptr(got, t[i].big, "big"));
		else
			t_check(got == t[i].big + t[i].exp,
				fmt_ptr(t[i].big + t[i].exp, t[i].big, "big"), fmt_ptr(got, t[i].big, "big"));
	}
	return (t_end());
}
