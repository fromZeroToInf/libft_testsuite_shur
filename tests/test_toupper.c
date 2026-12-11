#include "../tester.h"
#include <ctype.h>

int	main(void)
{
	int	in[] = {'a', 'z', 'm', 'A', 'Z', '`', '{', '@', '[', '0', ' ', '\0',
		-1, 128, 255};
	int	i;

	t_start("ft_toupper", ARRAY_LEN(in));
	for (i = 0; i < ARRAY_LEN(in); i++)
	{
		t_case("compare with toupper", "c=%s", fmt_char(in[i]));
		t_int(ft_toupper(in[i]), toupper(in[i]));
	}
	return (t_end());
}
