#include "../tester.h"
#include <string.h>

static void	to_upper(void *content)
{
	char	*s;

	s = content;
	while (*s)
	{
		if (*s >= 'a' && *s <= 'z')
			*s = *s - 'a' + 'A';
		s++;
	}
}

int	main(void)
{
	const char	*c[] = {"new", "old", "abc"};
	t_list		*lst;

	t_start("ft_lstiter", 2);
	t_case("apply f to every node", "lst=[\"new\", \"old\", \"abc\"], f=toupper");
	lst = lst_make(3, c, 1);
	ft_lstiter(lst, to_upper);
	t_check(!strcmp(lst_str(lst), "[\"NEW\", \"OLD\", \"ABC\"]"),
		"[\"NEW\", \"OLD\", \"ABC\"]", lst_str(lst));
	lst_free(lst, 1);
	t_case("empty list", "lst=NULL, f=toupper");
	ft_lstiter(NULL, to_upper);
	t_check(1, "", "");
	return (t_end());
}
