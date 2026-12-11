#include "../tester.h"
#include <ctype.h>
#include <limits.h>

int	main(void)
{
	int	in[] = {0, 'a', 127, 128, -1, 255, 256, INT_MIN, INT_MAX};
	int	i;

	t_start("ft_isascii", ARRAY_LEN(in));
	for (i = 0; i < ARRAY_LEN(in); i++)
	{
		t_case("compare with isascii", "c=%s", fmt_char(in[i]));
		t_bool(ft_isascii(in[i]), isascii(in[i]));
	}
	return (t_end());
}
