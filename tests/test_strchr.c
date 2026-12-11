#include "../tester.h"
#include <string.h>

int	main(void)
{
	const char	*s = "abcdefabc123";
	int			c[] = {'a', 'c', 'f', '3', 'z', '\0', 'e' + 256, -1};
	const char	*desc[] = {"first char", "first of two", "middle", "last char",
		"not found", "c = \\0 finds terminator", "c > 255 is cast to char",
		"c = -1 (not found)"};
	int			i;

	t_start("ft_strchr", ARRAY_LEN(c) + 1);
	for (i = 0; i < ARRAY_LEN(c); i++)
	{
		t_case(desc[i], "s=%s, c=%s", fmt_str(s), fmt_char(c[i]));
		t_check(ft_strchr(s, c[i]) == strchr(s, c[i]),
			fmt_ptr(strchr(s, c[i]), s, "s"), fmt_ptr(ft_strchr(s, c[i]), s, "s"));
	}
	t_case("empty string, c = \\0", "s=\"\", c=0");
	s = "";
	t_check(ft_strchr(s, 0) == s, "s+0", fmt_ptr(ft_strchr(s, 0), s, "s"));
	return (t_end());
}
