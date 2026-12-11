#include "../tester.h"
#include <stdlib.h>

int	main(void)
{
	const char	*in[] = {"0", "42", "-42", "+42", "   42", " \t\n\v\f\r42",
		"42abc", "abc42", "", "-", "+", "++42", "--42", "+-42", "- 42",
		"1 0", "!1", "0042", "-0", "2147483647", "-2147483648"};
	int			i;

	t_start("ft_atoi", ARRAY_LEN(in));
	for (i = 0; i < ARRAY_LEN(in); i++)
	{
		t_case("compare with atoi", "nptr=%s", fmt_str(in[i]));
		t_int(ft_atoi(in[i]), atoi(in[i]));
	}
	return (t_end());
}
