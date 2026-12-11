#include "../tester.h"
#include <string.h>

int	main(void)
{
	struct { const char *s1; const char *s2; size_t n; const char *desc; } t[] = {
		{"Hello World!", "Hello World!", 12, "equal"},
		{"Hello World!", "Hello ", 6, "equal in first n"},
		{"Hello World!", "Hello ", 7, "s2 shorter"},
		{"Hello ", "Hello World!", 7, "s1 shorter"},
		{"abc", "abd", 3, "last char differs"},
		{"abc", "abd", 2, "difference after n"},
		{"abc", "xyz", 0, "n = 0"},
		{"", "", 5, "both empty"},
		{"", "a", 1, "s1 empty"},
		{"abc", "abc", 100, "n larger than strings"},
		{"test\200", "test\0", 6, "compare as unsigned char"},
		{"a\0b", "a\0c", 3, "stops at \\0"},
	};
	int	i;

	t_start("ft_strncmp", ARRAY_LEN(t));
	for (i = 0; i < ARRAY_LEN(t); i++)
	{
		t_case(t[i].desc, "s1=%s, s2=%s, n=%zu", fmt_str(t[i].s1), fmt_str(t[i].s2), t[i].n);
		t_sign(ft_strncmp(t[i].s1, t[i].s2, t[i].n), strncmp(t[i].s1, t[i].s2, t[i].n));
	}
	return (t_end());
}
