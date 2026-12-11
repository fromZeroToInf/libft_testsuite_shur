#include "../tester.h"
#include <stdlib.h>

static int	g_calls;

static void	del(void *content)
{
	g_calls++;
	free(content);
}

int	main(void)
{
	const char	*c[] = {"a", "b", "c"};
	t_list		*lst;

	t_start("ft_lstclear", 2);
	t_case("clear list", "lst=[\"a\", \"b\", \"c\"]");
	lst = lst_make(3, c, 1);
	ft_lstclear(&lst, del);
	t_check(lst == NULL && g_calls == 3, "lst = NULL, del called 3x",
		fmt("lst = %s, del called %dx", lst ? "not NULL" : "NULL", g_calls));
	t_case("empty list", "lst=NULL");
	g_calls = 0;
	lst = NULL;
	ft_lstclear(&lst, del);
	t_check(lst == NULL && g_calls == 0, "lst = NULL, del called 0x",
		fmt("lst = %s, del called %dx", lst ? "not NULL" : "NULL", g_calls));
	return (t_end());
}
