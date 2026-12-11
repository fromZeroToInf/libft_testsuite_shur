#include "../tester.h"
#include <string.h>

int	main(void)
{
	const char	*c[] = {"a", "b"};
	const char	*n[] = {"c"};
	t_list		*lst;
	t_list		*node;

	t_start("ft_lstadd_back", 2);
	t_case("add to list", "lst=[\"a\", \"b\"], new=\"c\"");
	lst = lst_make(2, c, 0);
	node = lst_make(1, n, 0);
	ft_lstadd_back(&lst, node);
	t_check(!strcmp(lst_str(lst), "[\"a\", \"b\", \"c\"]"),
		"[\"a\", \"b\", \"c\"]", lst_str(lst));
	lst_free(lst, 0);
	t_case("add to empty list", "lst=[], new=\"c\"");
	lst = NULL;
	node = lst_make(1, n, 0);
	ft_lstadd_back(&lst, node);
	t_check(lst == node && node->next == NULL, "[\"c\"]", lst_str(lst));
	lst_free(lst, 0);
	return (t_end());
}
