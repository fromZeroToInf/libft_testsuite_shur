#include "../tester.h"
#include <string.h>

int	main(void)
{
	const char	src[12] = "Hello World";
	size_t		n[] = {0, 1, 5, 11, 12};
	char		got[12];
	char		exp[12];
	void		*ret;
	int			i;

	t_start("ft_memcpy", ARRAY_LEN(n) + 1);
	for (i = 0; i < ARRAY_LEN(n); i++)
	{
		memset(got, '.', 12);
		memset(exp, '.', 12);
		t_case(n[i] == 0 ? "n = 0" : "copy n bytes",
			"dest=\"............\", src=\"Hello World\", n=%zu", n[i]);
		ret = ft_memcpy(got, src, n[i]);
		memcpy(exp, src, n[i]);
		t_mem(got, exp, 12);
		t_check(ret == got, "return dest", fmt_ptr(ret, got, "dest"));
	}
	memset(got, '.', 12);
	t_case("copies bytes after \\0", "src=\"ab\\0cd\", n=5");
	ft_memcpy(got, "ab\0cd", 5);
	t_mem(got, "ab\0cd", 5);
	return (t_end());
}
