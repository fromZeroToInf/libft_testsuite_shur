#include "../tester.h"
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

int	main(void)
{
	int		in[] = {0, 5, -5, 10, 100, 1345, 20000, -100, 9, -9,
		INT_MAX, INT_MIN};
	char	exp[32];
	char	*got;
	int		i;

	t_start("ft_itoa", ARRAY_LEN(in));
	for (i = 0; i < ARRAY_LEN(in); i++)
	{
		snprintf(exp, sizeof(exp), "%d", in[i]);
		t_case("int to string", "n=%d", in[i]);
		got = ft_itoa(in[i]);
		t_str(got, exp);
		free(got);
	}
	return (t_end());
}
