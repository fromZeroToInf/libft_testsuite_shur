#include "../tester.h"
#include <string.h>

int	main(void)
{
	struct { int dst; int src; size_t n; const char *desc; } t[] = {
		{0, 0, 0, "n = 0"},
		{0, 0, 5, "dest == src"},
		{2, 0, 5, "overlapping, dest > src"},
		{0, 2, 5, "overlapping, dest < src"},
		{1, 0, 9, "overlapping by one byte, dest > src"},
		{0, 1, 9, "overlapping by one byte, dest < src"},
		{5, 0, 5, "adjacent, no overlap"},
	};
	char	got[11];
	char	exp[11];
	void	*ret;
	int		i;

	t_start("ft_memmove", ARRAY_LEN(t) + 1);
	for (i = 0; i < ARRAY_LEN(t); i++)
	{
		memcpy(got, "0123456789", 11);
		memcpy(exp, "0123456789", 11);
		t_case(t[i].desc, "buf=\"0123456789\", dest=buf+%d, src=buf+%d, n=%zu",
			t[i].dst, t[i].src, t[i].n);
		ret = ft_memmove(got + t[i].dst, got + t[i].src, t[i].n);
		memmove(exp + t[i].dst, exp + t[i].src, t[i].n);
		t_mem(got, exp, 10);
		t_check(ret == got + t[i].dst, "return dest", fmt_ptr(ret, got, "buf"));
	}
	memset(got, '.', 11);
	t_case("separate buffers", "dest=\"..........\", src=\"Hello\", n=5");
	ft_memmove(got, "Hello", 5);
	t_mem(got, "Hello.....", 10);
	return (t_end());
}
