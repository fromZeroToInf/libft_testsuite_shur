#include "../tester.h"
#include <ctype.h>
#include <limits.h>

int	main(void)
{
	int	in[] = {'a', 'z', 'A', 'Z', '@', '[', '`', '{', '0', '+', '?', '\t',
		'\0', -1, 128, 255, INT_MIN, INT_MAX};
	int	i;

	t_start("ft_isalpha", ARRAY_LEN(in));
	for (i = 0; i < ARRAY_LEN(in); i++)
	{
		t_case("compare with isalpha", "c=%s", fmt_char(in[i]));
		t_bool(ft_isalpha(in[i]), (in[i] >= -1 && in[i] <= 255) ? isalpha(in[i]) : 0);
	}
	return (t_end());
}
