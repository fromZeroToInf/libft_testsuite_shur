#include "../tester.h"
#include <stdlib.h>

static char	add_index(unsigned int i, char c)
{
	return (c + i);
}

static char	to_upper(unsigned int i, char c)
{
	(void)i;
	if (c >= 'a' && c <= 'z')
		return (c - 'a' + 'A');
	return (c);
}

int	main(void)
{
	char	*got;

	t_start("ft_strmapi", 3);
	t_case("f gets the right index", "s=\"000000\", f=c+i");
	got = ft_strmapi("000000", add_index);
	t_str(got, "012345");
	free(got);
	t_case("apply f to every char", "s=\"Hello World!\", f=toupper");
	got = ft_strmapi("Hello World!", to_upper);
	t_str(got, "HELLO WORLD!");
	free(got);
	t_case("empty string", "s=\"\", f=toupper");
	got = ft_strmapi("", to_upper);
	t_str(got, "");
	free(got);
	return (t_end());
}
