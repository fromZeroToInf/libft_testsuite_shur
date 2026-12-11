#include "../tester.h"
#include <string.h>

int	main(void)
{
	struct { const char *src; size_t size; const char *desc; } t[] = {
		{"hello", 0, "size = 0: dst unchanged"},
		{"hello", 1, "size = 1: only \\0"},
		{"hello", 3, "size smaller than src"},
		{"hello", 5, "size = strlen(src)"},
		{"hello", 6, "size = strlen(src) + 1"},
		{"hello", 10, "size larger than src"},
		{"", 10, "empty src"},
	};
	char	got[10];
	char	exp[10];
	size_t	rg;
	size_t	re;
	int		i;

	t_start("ft_strlcpy", ARRAY_LEN(t));
	for (i = 0; i < ARRAY_LEN(t); i++)
	{
		memset(got, '.', 9);
		got[9] = '\0';
		memset(exp, '.', 9);
		exp[9] = '\0';
		t_case(t[i].desc, "dst=\".........\", src=%s, size=%zu",
			fmt_str(t[i].src), t[i].size);
		rg = ft_strlcpy(got, t[i].src, t[i].size);
		re = strlcpy(exp, t[i].src, t[i].size);
		t_check(rg == re && !memcmp(got, exp, 10),
			fmt("return %zu, dst %s", re, fmt_mem(exp, 10)),
			fmt("return %zu, dst %s", rg, fmt_mem(got, 10)));
	}
	return (t_end());
}
