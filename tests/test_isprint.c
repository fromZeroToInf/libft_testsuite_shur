#include "../tester.h"
#include <ctype.h>
#include <limits.h>

int	main(void)
{
	int	in[] = {-1, 0, 9, 31, 32, 33, 48, 96, 126, 127, 128, 255, INT_MIN, INT_MAX};
	int	i;

	t_start("ft_isprint", ARRAY_LEN(in));
	for (i = 0; i < ARRAY_LEN(in); i++)
	{
		t_case("compare with isprint", "c=%s", fmt_char(in[i]));
		t_bool(ft_isprint(in[i]), (in[i] >= -1 && in[i] <= 255) ? isprint(in[i]) : 0);
	}
	return (t_end());
}
