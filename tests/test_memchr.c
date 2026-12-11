#include "../tester.h"
#include <string.h>

int	main(void)
{
	const char	s[] = "hello\0world";
	struct { int c; size_t n; const char *desc; } t[] = {
		{'h', 11, "first byte"},
		{'o', 11, "first of two"},
		{'w', 11, "after \\0"},
		{'\0', 11, "find \\0"},
		{'a', 11, "not found"},
		{'w', 5, "beyond n"},
		{'h', 0, "n = 0"},
		{'o' + 256, 11, "c > 255 is cast to unsigned char"},
		{-1, 11, "c = -1 (not found)"},
	};
	const char	u[] = {'a', (char)200, 'b'};
	int			i;

	t_start("ft_memchr", ARRAY_LEN(t) + 1);
	for (i = 0; i < ARRAY_LEN(t); i++)
	{
		t_case(t[i].desc, "s=\"hello\\0world\", c=%s, n=%zu", fmt_char(t[i].c), t[i].n);
		t_check(ft_memchr(s, t[i].c, t[i].n) == memchr(s, t[i].c, t[i].n),
			fmt_ptr(memchr(s, t[i].c, t[i].n), s, "s"),
			fmt_ptr(ft_memchr(s, t[i].c, t[i].n), s, "s"));
	}
	t_case("byte > 127", "s={'a', 200, 'b'}, c=200, n=3");
	t_check(ft_memchr(u, 200, 3) == u + 1, "s+1", fmt_ptr(ft_memchr(u, 200, 3), u, "s"));
	return (t_end());
}
