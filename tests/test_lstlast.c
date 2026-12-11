#include "../tester.h"

int	main(void)
{
	const char	*c[] = {"a", "b", "c"};
	t_list		*lst;
	t_list		*got;

	t_start("ft_lstlast", 3);
	t_case("last of three", "lst=[\"a\", \"b\", \"c\"]");
	lst = lst_make(3, c, 0);
	got = ft_lstlast(lst);
	t_check(got == lst->next->next, "node \"c\"", got ? lst_str(got) : "NULL");
	lst_free(lst, 0);
	t_case("single node", "lst=[\"a\"]");
	lst = lst_make(1, c, 0);
	got = ft_lstlast(lst);
	t_check(got == lst, "node \"a\"", got ? lst_str(got) : "NULL");
	lst_free(lst, 0);
	t_case("empty list", "lst=NULL");
	got = ft_lstlast(NULL);
	t_check(got == NULL, "NULL", "not NULL");
	return (t_end());
}
