#include "../tester.h"
#include <stdlib.h>

static int	g_calls;
static void	*g_last;

static void	del(void *content)
{
	g_calls++;
	g_last = content;
	free(content);
}

int	main(void)
{
	const char	*c[] = {"a", "b"};
	t_list		*lst;
	t_list		*second;
	void		*content;

	t_start("ft_lstdelone", 1);
	t_case("del called once on content, next kept", "lst=[\"a\", \"b\"], delete first");
	lst = lst_make(2, c, 1);
	second = lst->next;
	content = lst->content;
	ft_lstdelone(lst, del);
	t_check(g_calls == 1 && g_last == content,
		"del called 1x with the node's content",
		fmt("del called %dx%s", g_calls, g_calls && g_last != content
			? " with wrong pointer" : ""));
	lst_free(second, 1);
	return (t_end());
}
