#ifndef TESTER_H
# define TESTER_H

# include <stddef.h>

/* ---- libft prototypes (as in the subject) --------------------------------
 * The tester uses its own prototypes instead of your libft.h, so it compiles
 * even if your header differs. */

typedef struct s_list
{
	void			*content;
	struct s_list	*next;
}	t_list;

/* part 1 */
int		ft_isalpha(int c);
int		ft_isdigit(int c);
int		ft_isalnum(int c);
int		ft_isascii(int c);
int		ft_isprint(int c);
size_t	ft_strlen(const char *s);
void	*ft_memset(void *s, int c, size_t n);
void	ft_bzero(void *s, size_t n);
void	*ft_memcpy(void *dest, const void *src, size_t n);
void	*ft_memmove(void *dest, const void *src, size_t n);
size_t	ft_strlcpy(char *dst, const char *src, size_t size);
size_t	ft_strlcat(char *dst, const char *src, size_t size);
int		ft_toupper(int c);
int		ft_tolower(int c);
char	*ft_strchr(const char *s, int c);
char	*ft_strrchr(const char *s, int c);
int		ft_strncmp(const char *s1, const char *s2, size_t n);
void	*ft_memchr(const void *s, int c, size_t n);
int		ft_memcmp(const void *s1, const void *s2, size_t n);
char	*ft_strnstr(const char *big, const char *little, size_t len);
int		ft_atoi(const char *nptr);
void	*ft_calloc(size_t nmemb, size_t size);
char	*ft_strdup(const char *s);

/* part 2 */
char	*ft_substr(char const *s, unsigned int start, size_t len);
char	*ft_strjoin(char const *s1, char const *s2);
char	*ft_strtrim(char const *s1, char const *set);
char	**ft_split(char const *s, char c);
char	*ft_itoa(int n);
char	*ft_strmapi(char const *s, char (*f)(unsigned int, char));
void	ft_striteri(char *s, void (*f)(unsigned int, char *));
void	ft_putchar_fd(char c, int fd);
void	ft_putstr_fd(char *s, int fd);
void	ft_putendl_fd(char *s, int fd);
void	ft_putnbr_fd(int n, int fd);

/* part 3 */
t_list	*ft_lstnew(void *content);
void	ft_lstadd_front(t_list **lst, t_list *new);
int		ft_lstsize(t_list *lst);
t_list	*ft_lstlast(t_list *lst);
void	ft_lstadd_back(t_list **lst, t_list *new);
void	ft_lstdelone(t_list *lst, void (*del)(void *));
void	ft_lstclear(t_list **lst, void (*del)(void *));
void	ft_lstiter(t_list *lst, void (*f)(void *));
t_list	*ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *));

/* ---- tester API -----------------------------------------------------------
 * t_start("ft_x", n)          begin, n = number of cases (planned)
 * t_case("desc", "fmt", ...)  begin a case; fmt describes the input
 * t_check(ok, exp, got)       a case passes if all its checks pass
 * t_str / t_int / t_bool / t_sign / t_mem   common checks
 * return (t_end());           print result line + failures, exit code
 */

void		t_start(const char *name, int planned);
void		t_case(const char *desc, const char *input_fmt, ...);
void		t_check(int ok, const char *exp, const char *got);
int			t_end(void);

void		t_str(const char *got, const char *exp);
void		t_int(long got, long exp);
void		t_bool(int got, int exp);
void		t_sign(int got, int exp);
void		t_mem(const void *got, const void *exp, size_t n);

/* formatting helpers for the input / expected / got lines.
 * They return short-lived buffers (valid for the next few calls).
 *   fmt_str(s)             string in quotes, tabs/newlines escaped, NULL -> NULL
 *   fmt_mem(p, n)          n bytes in quotes, \0 made visible
 *   fmt("%d", 42)          like printf, but into a buffer -> 42
 *   fmt_ptr(s + 3, s, "s") pointer as offset from a base  -> s+3 (or NULL)
 *   fmt_char('a')          char with its value            -> 'a' (97) */
const char	*fmt_str(const char *s);
const char	*fmt_mem(const void *p, size_t n);
const char	*fmt(const char *format, ...);
const char	*fmt_ptr(const void *p, const void *base, const char *name);
const char	*fmt_char(int c);

/* number of elements in a fixed-size array */
# define ARRAY_LEN(arr) ((int)(sizeof(arr) / sizeof((arr)[0])))

/* capture what fn writes to a file descriptor; returns malloc'd string */
char		*capture_fd(void (*fn)(void *arg, int fd), void *arg);

/* list helpers that do NOT use your libft */
t_list		*lst_make(int n, const char **contents, int dup);
void		lst_free(t_list *lst, int free_content);
const char	*lst_str(t_list *lst);

#endif
