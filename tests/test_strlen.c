#include "../tester.h"
#include <string.h>
#include <stdlib.h>

int	main(void)
{
	const char	*in[] = {"Hello World", "", "a", "\t\n ", "abc\0def"};
	char		*big;
	int			i;

	t_start("ft_strlen", ARRAY_LEN(in) + 1);
	for (i = 0; i < ARRAY_LEN(in); i++)
	{
		t_case("compare with strlen", "s=%s", fmt_str(in[i]));
		t_int((long)ft_strlen(in[i]), (long)strlen(in[i]));
	}
	big = malloc(100001);
	memset(big, 'x', 100000);
	big[100000] = '\0';
	t_case("long string", "s=100000 x 'x'");
	t_int((long)ft_strlen(big), 100000);
	free(big);
	return (t_end());
}
