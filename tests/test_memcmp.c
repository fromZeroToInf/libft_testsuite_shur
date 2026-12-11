#include "../tester.h"
#include <string.h>

int	main(void)
{
	struct { const char *s1; const char *s2; size_t n; const char *desc; } t[] = {
		{"Hello", "Hello", 5, "equal"},
		{"Hello", "Help!", 3, "equal in first n"},
		{"Hello", "Help!", 4, "differs at n"},
		{"abc", "abd", 3, "last byte differs"},
		{"abc", "xyz", 0, "n = 0"},
		{"a\0b", "a\0c", 3, "does not stop at \\0"},
		{"a\0b", "a\0b", 3, "equal with \\0 inside"},
		{"\200", "\0", 1, "compare as unsigned char"},
	};
	int	i;

	t_start("ft_memcmp", ARRAY_LEN(t));
	for (i = 0; i < ARRAY_LEN(t); i++)
	{
		t_case(t[i].desc, "s1=%s, s2=%s, n=%zu",
			fmt_mem(t[i].s1, t[i].n), fmt_mem(t[i].s2, t[i].n), t[i].n);
		t_sign(ft_memcmp(t[i].s1, t[i].s2, t[i].n), memcmp(t[i].s1, t[i].s2, t[i].n));
	}
	return (t_end());
}
