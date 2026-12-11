#include "../tester.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char	*arr_str(char **arr)
{
	char	buf[400];
	size_t	j;
	int		i;

	if (!arr)
		return ("NULL");
	j = 0;
	buf[j++] = '{';
	for (i = 0; arr[i] && i < 10 && j < 300; i++)
		j += snprintf(buf + j, sizeof(buf) - j, "%s, ", fmt_str(arr[i]));
	snprintf(buf + j, sizeof(buf) - j, "%sNULL}", arr[i] ? "..., " : "");
	return (fmt("%s", buf));
}

static int	arr_eq(char **got, const char **exp)
{
	int	i;

	if (!got)
		return (0);
	for (i = 0; exp[i]; i++)
		if (!got[i] || strcmp(got[i], exp[i]))
			return (0);
	return (got[i] == NULL);
}

static void	arr_free(char **arr)
{
	int	i;

	if (!arr)
		return ;
	for (i = 0; arr[i]; i++)
		free(arr[i]);
	free(arr);
}

int	main(void)
{
	const char	*e0[] = {"Hello", "World!", "This", "is", "comprehensive!", NULL};
	const char	*e1[] = {"Hello", NULL};
	const char	*e2[] = {NULL};
	const char	*e3[] = {"a", "b", "c", NULL};
	const char	*e4[] = {"\tHello", NULL};
	const char	*e5[] = {"no delimiter here", NULL};
	struct { const char *s; char c; const char **exp; const char *desc; } t[] = {
		{" Hello World! This is comprehensive!", ' ', e0, "words, leading delimiter"},
		{"Hello", ' ', e1, "one word"},
		{"", ' ', e2, "empty string"},
		{",,,", ',', e2, "only delimiters"},
		{",,a,,b,,c,,", ',', e3, "repeated delimiters"},
		{"\tHello ", ' ', e4, "other whitespace is not a delimiter"},
		{"no delimiter here", '\0', e5, "c = \\0"},
	};
	char	**got;
	int		i;

	t_start("ft_split", ARRAY_LEN(t));
	for (i = 0; i < ARRAY_LEN(t); i++)
	{
		t_case(t[i].desc, "s=%s, c=%s", fmt_str(t[i].s), fmt_char(t[i].c));
		got = ft_split(t[i].s, t[i].c);
		t_check(arr_eq(got, t[i].exp), arr_str((char **)t[i].exp), arr_str(got));
		arr_free(got);
	}
	return (t_end());
}
