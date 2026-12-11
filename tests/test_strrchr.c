#include "../tester.h"
#include <string.h>

int	main(void)
{
	const char	*s = "abcdefabc123";
	int			c[] = {'a', 'c', 'f', '3', 'z', '\0', 'a' + 256};
	const char	*desc[] = {"last of two", "last of two", "only one", "last char",
		"not found", "c = \\0 finds terminator", "c > 255 is cast to char"};
	const char	*e = "";
	int			i;

	t_start("ft_strrchr", ARRAY_LEN(c) + 2);
	for (i = 0; i < ARRAY_LEN(c); i++)
	{
		t_case(desc[i], "s=%s, c=%s", fmt_str(s), fmt_char(c[i]));
		t_check(ft_strrchr(s, c[i]) == strrchr(s, c[i]),
			fmt_ptr(strrchr(s, c[i]), s, "s"), fmt_ptr(ft_strrchr(s, c[i]), s, "s"));
	}
	t_case("empty string, c = \\0", "s=\"\", c=0");
	t_check(ft_strrchr(e, 0) == e, "s+0", fmt_ptr(ft_strrchr(e, 0), e, "s"));
	t_case("empty string, not found", "s=\"\", c='a'");
	t_check(ft_strrchr(e, 'a') == NULL, "NULL", fmt_ptr(ft_strrchr(e, 'a'), e, "s"));
	return (t_end());
}
