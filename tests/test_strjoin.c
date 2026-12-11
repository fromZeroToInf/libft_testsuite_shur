#include "../tester.h"
#include <stdlib.h>

int	main(void)
{
	struct { const char *s1; const char *s2; const char *exp; const char *desc; } t[] = {
		{"Hello ", "World", "Hello World", "two strings"},
		{"", "Hello World", "Hello World", "s1 empty"},
		{"Hello World", "", "Hello World", "s2 empty"},
		{"", "", "", "both empty"},
		{"a", "b", "ab", "one char each"},
	};
	char	*got;
	int		i;

	t_start("ft_strjoin", ARRAY_LEN(t));
	for (i = 0; i < ARRAY_LEN(t); i++)
	{
		t_case(t[i].desc, "s1=%s, s2=%s", fmt_str(t[i].s1), fmt_str(t[i].s2));
		got = ft_strjoin(t[i].s1, t[i].s2);
		t_str(got, t[i].exp);
		free(got);
	}
	return (t_end());
}
