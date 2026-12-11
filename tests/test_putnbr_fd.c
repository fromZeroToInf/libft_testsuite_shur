#include "../tester.h"
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

static void	run(void *arg, int fd)
{
	ft_putnbr_fd(*(int *)arg, fd);
}

int	main(void)
{
	int		in[] = {0, 5, -5, 42, -42, 1000, INT_MAX, INT_MIN};
	char	exp[32];
	char	*got;
	int		i;

	t_start("ft_putnbr_fd", ARRAY_LEN(in));
	for (i = 0; i < ARRAY_LEN(in); i++)
	{
		snprintf(exp, sizeof(exp), "%d", in[i]);
		t_case("write number", "n=%d", in[i]);
		got = capture_fd(run, &in[i]);
		t_str(got, exp);
		free(got);
	}
	return (t_end());
}
