#include "../tester.h"
#include <ctype.h>

int	main(void)
{
	int	in[] = {'A', 'Z', 'M', 'a', 'z', '@', '[', '`', '{', '0', ' ', '\0',
		-1, 128, 255};
	int	i;

	t_start("ft_tolower", ARRAY_LEN(in));
	for (i = 0; i < ARRAY_LEN(in); i++)
	{
		t_case("compare with tolower", "c=%s", fmt_char(in[i]));
		t_int(ft_tolower(in[i]), tolower(in[i]));
	}
	return (t_end());
}
