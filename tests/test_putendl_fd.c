#include "../tester.h"
#include <stdlib.h>

static void	run(void *arg, int fd)
{
	ft_putendl_fd((char *)arg, fd);
}

int	main(void)
{
	const char	*in[] = {"Hello World!", "", "a\tb"};
	const char	*exp[] = {"Hello World!\n", "\n", "a\tb\n"};
	char		*got;
	int			i;

	t_start("ft_putendl_fd", ARRAY_LEN(in));
	for (i = 0; i < ARRAY_LEN(in); i++)
	{
		t_case("write string + newline", "s=%s", fmt_str(in[i]));
		got = capture_fd(run, (void *)in[i]);
		t_str(got, exp[i]);
		free(got);
	}
	return (t_end());
}
