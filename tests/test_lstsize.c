#include "../tester.h"

int	main(void)
{
	const char	*c[] = {"a", "b", "c", "d", "e"};
	int			sizes[] = {0, 1, 2, 5};
	t_list		*lst;
	int			i;

	t_start("ft_lstsize", ARRAY_LEN(sizes));
	for (i = 0; i < ARRAY_LEN(sizes); i++)
	{
		lst = lst_make(sizes[i], c, 0);
		t_case("count nodes", "lst=%s", lst_str(lst));
		t_int(ft_lstsize(lst), sizes[i]);
		lst_free(lst, 0);
	}
	return (t_end());
}
