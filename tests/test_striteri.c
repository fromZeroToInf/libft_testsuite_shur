#include "../tester.h"

static void	add_index(unsigned int i, char *c)
{
	*c += i;
}

static void	to_upper(unsigned int i, char *c)
{
	(void)i;
	if (*c >= 'a' && *c <= 'z')
		*c = *c - 'a' + 'A';
}

int	main(void)
{
	char	s1[] = "000000";
	char	s2[] = "Hello World!";
	char	s3[] = "";

	t_start("ft_striteri", 3);
	t_case("f gets the right index", "s=\"000000\", f=c+i");
	ft_striteri(s1, add_index);
	t_str(s1, "012345");
	t_case("apply f in place", "s=\"Hello World!\", f=toupper");
	ft_striteri(s2, to_upper);
	t_str(s2, "HELLO WORLD!");
	t_case("empty string", "s=\"\", f=toupper");
	ft_striteri(s3, to_upper);
	t_str(s3, "");
	return (t_end());
}
