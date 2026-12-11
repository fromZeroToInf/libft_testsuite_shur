#include "../tester.h"
#include <stdlib.h>

int	main(void)
{
	struct { const char *s1; const char *set; const char *exp; const char *desc; } t[] = {
		{"123Hello World321", "123", "Hello World", "trim both sides"},
		{"  Hello  ", " ", "Hello", "spaces"},
		{"xxHello", "x", "Hello", "only left"},
		{"Hellox", "x", "Hello", "only right"},
		{"1 1Hello1World1 1", "1", " 1Hello1World1 ", "keep chars inside"},
		{"111111111", "1", "", "everything trimmed"},
		{"Hello", "", "Hello", "empty set"},
		{"", "x", "", "empty s1"},
		{"", "", "", "both empty"},
		{"Hello", "xyz", "Hello", "nothing to trim"},
	};
	char	*got;
	int		i;

	t_start("ft_strtrim", ARRAY_LEN(t));
	for (i = 0; i < ARRAY_LEN(t); i++)
	{
		t_case(t[i].desc, "s1=%s, set=%s", fmt_str(t[i].s1), fmt_str(t[i].set));
		got = ft_strtrim(t[i].s1, t[i].set);
		t_str(got, t[i].exp);
		free(got);
	}
	return (t_end());
}
