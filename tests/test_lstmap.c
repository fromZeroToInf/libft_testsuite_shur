#include "../tester.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void	*to_upper(void *content)
{
	char	*s;
	int		i;

	s = strdup(content);
	for (i = 0; s && s[i]; i++)
		if (s[i] >= 'a' && s[i] <= 'z')
			s[i] = s[i] - 'a' + 'A';
	return (s);
}

int	main(void)
{
	const char	*c[] = {"one", "two", "three"};
	t_list		*lst;
	t_list		*got;
	char		before[128];

	t_start("ft_lstmap", 3);
	lst = lst_make(3, c, 1);
	snprintf(before, sizeof(before), "%s", lst_str(lst));
	t_case("new list with f applied", "lst=[\"one\", \"two\", \"three\"], f=toupper");
	got = ft_lstmap(lst, to_upper, free);
	t_check(got && got != lst && !strcmp(lst_str(got), "[\"ONE\", \"TWO\", \"THREE\"]"),
		"[\"ONE\", \"TWO\", \"THREE\"]", lst_str(got));
	t_case("original list unchanged", "lst=[\"one\", \"two\", \"three\"]");
	t_check(!strcmp(lst_str(lst), before), before, lst_str(lst));
	lst_free(got, 1);
	lst_free(lst, 1);
	t_case("empty list", "lst=NULL");
	got = ft_lstmap(NULL, to_upper, free);
	t_check(got == NULL, "NULL", lst_str(got));
	lst_free(got, 1);
	return (t_end());
}
