#include "../tester.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static int	is_zero(const unsigned char *p, size_t n)
{
	size_t	i;

	for (i = 0; i < n; i++)
		if (p[i])
			return (0);
	return (1);
}

int	main(void)
{
	struct { size_t nmemb; size_t size; const char *desc; } t[] = {
		{1, 1, "one byte"},
		{10, 1, "10 bytes"},
		{100, 8, "100 x 8 bytes"},
		{1000, 1, "1000 bytes"},
	};
	unsigned char	*p;
	int				i;

	t_start("ft_calloc", ARRAY_LEN(t) + 4);
	for (i = 0; i < ARRAY_LEN(t); i++)
	{
		t_case(t[i].desc, "nmemb=%zu, size=%zu", t[i].nmemb, t[i].size);
		p = ft_calloc(t[i].nmemb, t[i].size);
		t_check(p != NULL && is_zero(p, t[i].nmemb * t[i].size),
			"non-NULL, all bytes 0", p ? "memory not zeroed" : "NULL");
		free(p);
	}
	t_case("nmemb = 0 (NULL or freeable pointer)", "nmemb=0, size=1");
	free(ft_calloc(0, 1));
	t_check(1, "", "");
	t_case("size = 0 (NULL or freeable pointer)", "nmemb=1, size=0");
	free(ft_calloc(1, 0));
	t_check(1, "", "");
	t_case("overflow nmemb * size", "nmemb=SIZE_MAX, size=2");
	p = ft_calloc(SIZE_MAX, 2);
	t_check(p == NULL, "NULL", "non-NULL (nmemb * size overflowed)");
	free(p);
	t_case("overflow nmemb * size", "nmemb=SIZE_MAX / 2 + 2, size=2");
	p = ft_calloc(SIZE_MAX / 2 + 2, 2);
	t_check(p == NULL, "NULL", "non-NULL (nmemb * size overflowed)");
	free(p);
	return (t_end());
}
