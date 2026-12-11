#include "../tester.h"
#include <stdlib.h>
#include <string.h>

int	main(void)
{
	const char	*in[] = {"abcd", "", "Hello World!", "a\tb\nc"};
	char		*got;
	int			i;

	t_start("ft_strdup", ARRAY_LEN(in));
	for (i = 0; i < ARRAY_LEN(in); i++)
	{
		t_case("copy of s", "s=%s", fmt_str(in[i]));
		got = ft_strdup(in[i]);
		t_str(got, in[i]);
		t_check(got != in[i], "new pointer", "same pointer as s");
		free(got);
	}
	return (t_end());
}
