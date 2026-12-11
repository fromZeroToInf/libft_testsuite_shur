#include "../tester.h"
#include <stdlib.h>

int	main(void)
{
	char	content[] = "new";
	t_list	*node;

	t_start("ft_lstnew", 2);
	t_case("content set, next = NULL", "content=\"new\"");
	node = ft_lstnew(content);
	t_check(node && node->content == content && node->next == NULL,
		"{content=\"new\", next=NULL}",
		node ? fmt("{content=%s, next=%s}", node->content == content ? "\"new\""
			: "wrong pointer", node->next ? "not NULL" : "NULL") : "NULL");
	free(node);
	t_case("content NULL", "content=NULL");
	node = ft_lstnew(NULL);
	t_check(node && node->content == NULL && node->next == NULL,
		"{content=NULL, next=NULL}", node ? "content or next not NULL" : "NULL");
	free(node);
	return (t_end());
}
