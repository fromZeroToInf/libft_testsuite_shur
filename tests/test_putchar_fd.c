#include "../tester.h"
#include <stdlib.h>

static void	run(void *arg, int fd)
{
	ft_putchar_fd(*(char *)arg, fd);
}

int	main(void)
{
	char	in[] = {'1', 'a', ' ', '\n'};
	char	exp[2];
	char	*got;
	int		i;

	t_start("ft_putchar_fd", ARRAY_LEN(in));
	for (i = 0; i < ARRAY_LEN(in); i++)
	{
		exp[0] = in[i];
		exp[1] = '\0';
		t_case("write one char", "c=%s", fmt_char(in[i]));
		got = capture_fd(run, &in[i]);
		t_str(got, exp);
		free(got);
	}
	return (t_end());
}
