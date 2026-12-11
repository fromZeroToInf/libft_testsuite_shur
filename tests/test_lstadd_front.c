#include "../tester.h"
#include <string.h>

int	main(void)
{
	const char	*c[] = {"b", "c"};
	const char	*n[] = {"a"};
	t_list		*lst;
	t_list		*node;

	t_start("ft_lstadd_front", 2);
	t_case("add to list", "lst=[\"b\", \"c\"], new=\"a\"");
	lst = lst_make(2, c, 0);
	node = lst_make(1, n, 0);
	ft_lstadd_front(&lst, node);
	t_check(lst == node && lst_str(lst) && !strcmp(lst_str(lst), "[\"a\", \"b\", \"c\"]"),
		"[\"a\", \"b\", \"c\"]", lst_str(lst));
	lst_free(lst, 0);
	t_case("add to empty list", "lst=[], new=\"a\"");
	lst = NULL;
	node = lst_make(1, n, 0);
	ft_lstadd_front(&lst, node);
	t_check(lst == node && node->next == NULL, "[\"a\"]", lst_str(lst));
	lst_free(lst, 0);
	return (t_end());
}
