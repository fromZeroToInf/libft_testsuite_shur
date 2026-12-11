#include "../tester.h"
#include <string.h>
#include <strings.h>

int	main(void)
{
	size_t	n[] = {0, 1, 3, 6};
	char	got[7];
	char	exp[7];
	int		i;

	t_start("ft_bzero", ARRAY_LEN(n));
	for (i = 0; i < ARRAY_LEN(n); i++)
	{
		memcpy(got, "111111", 7);
		memcpy(exp, "111111", 7);
		t_case(n[i] == 0 ? "n = 0 changes nothing" : "zero first n bytes",
			"s=\"111111\", n=%zu", n[i]);
		ft_bzero(got, n[i]);
		bzero(exp, n[i]);
		t_mem(got, exp, 7);
	}
	return (t_end());
}
