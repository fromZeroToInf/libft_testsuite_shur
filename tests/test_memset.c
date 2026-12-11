#include "../tester.h"
#include <string.h>

int	main(void)
{
	struct { int c; size_t n; const char *desc; } t[] = {
		{'A', 0, "n = 0"},
		{'A', 1, "one byte"},
		{'A', 5, "part of the buffer"},
		{'A', 12, "whole buffer"},
		{'\0', 6, "set to zero"},
		{'A' + 256, 4, "c > 255 is cast to unsigned char"},
		{-1, 3, "negative c"},
	};
	char	got[12];
	char	exp[12];
	void	*ret;
	int		i;

	t_start("ft_memset", ARRAY_LEN(t));
	for (i = 0; i < ARRAY_LEN(t); i++)
	{
		memcpy(got, "Hello World", 12);
		memcpy(exp, "Hello World", 12);
		t_case(t[i].desc, "s=\"Hello World\", c=%d, n=%zu", t[i].c, t[i].n);
		ret = ft_memset(got, t[i].c, t[i].n);
		memset(exp, t[i].c, t[i].n);
		t_mem(got, exp, 11);
		t_check(ret == got, "return s", fmt_ptr(ret, got, "s"));
	}
	return (t_end());
}
