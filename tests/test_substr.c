#include "../tester.h"
#include <stdint.h>
#include <stdlib.h>

int	main(void)
{
	struct { const char *s; unsigned int start; size_t len; const char *exp; const char *desc; } t[] = {
		{"abcdefghij", 3, 4, "defg", "middle"},
		{"abcdefghij", 0, 3, "abc", "from the start"},
		{"abcdefghij", 7, 3, "hij", "until the end"},
		{"abcdefghij", 7, 100, "hij", "len longer than rest"},
		{"abcdefghij", 0, 100, "abcdefghij", "whole string"},
		{"abcdefghij", 3, 0, "", "len = 0"},
		{"abcdefghij", 10, 1, "", "start = strlen(s)"},
		{"abcdefghij", 30, 1, "", "start beyond strlen(s)"},
		{"", 0, 1, "", "empty s"},
		{"", 1, 1, "", "empty s, start = 1"},
		{"hola", 0, SIZE_MAX, "hola", "len = SIZE_MAX"},
	};
	char	*got;
	int		i;

	t_start("ft_substr", ARRAY_LEN(t));
	for (i = 0; i < ARRAY_LEN(t); i++)
	{
		t_case(t[i].desc, "s=%s, start=%u, len=%zu", fmt_str(t[i].s), t[i].start, t[i].len);
		got = ft_substr(t[i].s, t[i].start, t[i].len);
		t_str(got, t[i].exp);
		free(got);
	}
	return (t_end());
}
