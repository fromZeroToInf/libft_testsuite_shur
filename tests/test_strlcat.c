#include "../tester.h"
#include <string.h>

int	main(void)
{
	struct { const char *dst; const char *src; size_t size; const char *desc; } t[] = {
		{"Hello", " World", 0, "size = 0"},
		{"Hello", " World", 3, "size < strlen(dst)"},
		{"Hello", " World", 5, "size = strlen(dst)"},
		{"Hello", " World", 6, "size = strlen(dst) + 1: no room"},
		{"Hello", " World", 8, "size cuts src"},
		{"Hello", " World", 12, "exact fit"},
		{"Hello", " World", 20, "plenty of room"},
		{"", "abc", 20, "empty dst"},
		{"abc", "", 20, "empty src"},
	};
	char	got[20];
	char	exp[20];
	size_t	rg;
	size_t	re;
	int		i;

	t_start("ft_strlcat", ARRAY_LEN(t));
	for (i = 0; i < ARRAY_LEN(t); i++)
	{
		memset(got, '.', 20);
		memset(exp, '.', 20);
		strcpy(got, t[i].dst);
		strcpy(exp, t[i].dst);
		t_case(t[i].desc, "dst=%s, src=%s, size=%zu",
			fmt_str(t[i].dst), fmt_str(t[i].src), t[i].size);
		rg = ft_strlcat(got, t[i].src, t[i].size);
		re = strlcat(exp, t[i].src, t[i].size);
		t_check(rg == re && !memcmp(got, exp, 20),
			fmt("return %zu, dst %s", re, fmt_mem(exp, 13)),
			fmt("return %zu, dst %s", rg, fmt_mem(got, 13)));
	}
	return (t_end());
}
