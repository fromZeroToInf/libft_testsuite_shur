#include "../tester.h"
#include <ctype.h>
#include <limits.h>

int	main(void)
{
	int	in[] = {'0', '9', '/', ':', 'a', '!', '\0', -1, 128, 255, INT_MIN, INT_MAX};
	int	i;

	t_start("ft_isdigit", ARRAY_LEN(in));
	for (i = 0; i < ARRAY_LEN(in); i++)
	{
		t_case("compare with isdigit", "c=%s", fmt_char(in[i]));
		t_bool(ft_isdigit(in[i]), (in[i] >= -1 && in[i] <= 255) ? isdigit(in[i]) : 0);
	}
	return (t_end());
}
