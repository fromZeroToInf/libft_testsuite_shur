#define _GNU_SOURCE
#include "tester.h"
#include <signal.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define TIMEOUT_SEC   2
#define MAX_SHOWN     5      /* failing cases shown per function */
#define DETAILS_SIZE  16384

#define GREEN "\033[32m"
#define RED   "\033[31m"
#define RESET "\033[0m"

static const char	*g_name = "";
static int			g_planned;
static int			g_ran;
static int			g_passed;
static int			g_in_case;
static int			g_case_failed;
static int			g_shown;
static int			g_more;
static int			g_color;
static char			g_desc[256];
static char			g_input[1024];
static char			g_details[DETAILS_SIZE];
static size_t		g_details_len;

/* ---- output helpers (also used from the signal handler: write() only) ---- */

static void	put(const char *s)
{
	ssize_t	r;

	r = write(1, s, strlen(s));
	(void)r;
}

static void	put_num(long n, int width, int left)
{
	char	buf[32];
	char	out[64];
	int		len;
	int		i;

	len = 0;
	if (n == 0)
		buf[len++] = '0';
	while (n > 0)
	{
		buf[len++] = '0' + n % 10;
		n /= 10;
	}
	i = 0;
	while (!left && len + i < width)
		out[i++] = ' ';
	while (len > 0)
		out[i++] = buf[--len];
	while (left && i < width)
		out[i++] = ' ';
	out[i] = '\0';
	put(out);
}

static void	put_line(const char *status, int total)
{
	const char	*col;
	int			i;

	col = (g_passed == total && !strcmp(status, "OK")) ? GREEN : RED;
	put(" ");
	put(g_name);
	i = (int)strlen(g_name);
	while (i++ < 50)
		put(" ");
	if (g_color)
		put(col);
	put_num(g_passed, 3, 0);
	put(" / ");
	put_num(total, 3, 1);
	if (g_color)
		put(RESET);
	put(" ");
	if (g_color)
		put(col);
	put(status);
	if (g_color)
		put(RESET);
	put("\n");
}

static void	put_details(void)
{
	ssize_t	r;

	r = write(1, g_details, g_details_len);
	(void)r;
	if (g_more > 0)
	{
		put(" ");
		put(g_name);
		put("  ... and ");
		put_num(g_more, 0, 0);
		put(" more failing case(s)\n\n");
	}
}

static void	add_details(const char *fmt, ...)
{
	va_list	ap;
	int		n;

	if (g_details_len >= DETAILS_SIZE - 1)
		return ;
	va_start(ap, fmt);
	n = vsnprintf(g_details + g_details_len, DETAILS_SIZE - g_details_len, fmt, ap);
	va_end(ap);
	if (n > 0)
		g_details_len += (size_t)n;
	if (g_details_len > DETAILS_SIZE - 1)
		g_details_len = DETAILS_SIZE - 1;
}

/* ---- crash / timeout ----------------------------------------------------- */

static void	on_signal(int sig)
{
	const char	*status;

	status = "CRASH";
	if (sig == SIGSEGV)
		status = "SEGV";
	else if (sig == SIGBUS)
		status = "BUS";
	else if (sig == SIGABRT)
		status = "ABRT";
	else if (sig == SIGFPE)
		status = "FPE";
	else if (sig == SIGALRM)
		status = "TIMEOUT";
	put_line(status, g_planned);
	put_details();
	put(" ");
	put(g_name);
	put(sig == SIGALRM ? "  timed out in case " : "  crashed in case ");
	put_num(g_ran, 0, 0);
	put(": ");
	put(g_desc);
	put("\n");
	if (g_input[0])
	{
		put("   input:    ");
		put(g_input);
		put("\n");
	}
	put("\n");
	_exit(2);
}

void	t_start(const char *name, int planned)
{
	static char			altstack[65536];
	stack_t				ss;
	struct sigaction	sa;

	g_name = name;
	g_planned = planned;
	g_color = isatty(1);
	setvbuf(stdout, NULL, _IONBF, 0);
	ss.ss_sp = altstack;
	ss.ss_size = sizeof(altstack);
	ss.ss_flags = 0;
	sigaltstack(&ss, NULL);
	memset(&sa, 0, sizeof(sa));
	sa.sa_handler = on_signal;
	sa.sa_flags = SA_ONSTACK;
	sigaction(SIGSEGV, &sa, NULL);
	sigaction(SIGBUS, &sa, NULL);
	sigaction(SIGABRT, &sa, NULL);
	sigaction(SIGFPE, &sa, NULL);
	sigaction(SIGALRM, &sa, NULL);
	alarm(TIMEOUT_SEC);
}

/* ---- cases and checks ---------------------------------------------------- */

static void	finish_case(void)
{
	if (g_in_case && !g_case_failed)
		g_passed++;
	g_in_case = 0;
}

void	t_case(const char *desc, const char *input_fmt, ...)
{
	va_list	ap;

	finish_case();
	g_ran++;
	g_in_case = 1;
	g_case_failed = 0;
	snprintf(g_desc, sizeof(g_desc), "%s", desc);
	g_input[0] = '\0';
	if (input_fmt)
	{
		va_start(ap, input_fmt);
		vsnprintf(g_input, sizeof(g_input), input_fmt, ap);
		va_end(ap);
	}
}

void	t_check(int ok, const char *exp, const char *got)
{
	if (ok || g_case_failed)
		return ;
	g_case_failed = 1;
	if (g_shown >= MAX_SHOWN)
	{
		g_more++;
		return ;
	}
	g_shown++;
	add_details(" %s  case %d: %s\n", g_name, g_ran, g_desc);
	if (g_input[0])
		add_details("   input:    %s\n", g_input);
	add_details("   expected: %s\n   got:      %s\n\n", exp, got);
}

int	t_end(void)
{
	int	total;

	alarm(0);
	finish_case();
	if (g_ran != g_planned)
		fprintf(stderr, "tester bug: %s planned %d cases, ran %d\n",
			g_name, g_planned, g_ran);
	total = g_ran;
	put_line(g_passed == total ? "OK" : "FAIL", total);
	put_details();
	return (g_passed == total ? 0 : 1);
}

/* ---- common checks ------------------------------------------------------- */

void	t_str(const char *got, const char *exp)
{
	int	ok;

	if (!got || !exp)
		ok = (got == exp);
	else
		ok = (strcmp(got, exp) == 0);
	t_check(ok, fmt_str(exp), fmt_str(got));
}

void	t_int(long got, long exp)
{
	t_check(got == exp, fmt("%ld", exp), fmt("%ld", got));
}

void	t_bool(int got, int exp)
{
	t_check((got != 0) == (exp != 0), exp ? "nonzero" : "0",
		got ? fmt("nonzero (%d)", got) : "0");
}

static const char	*sign_str(int v)
{
	if (v < 0)
		return ("< 0");
	if (v > 0)
		return ("> 0");
	return ("0");
}

void	t_sign(int got, int exp)
{
	int	ok;

	ok = (got < 0 && exp < 0) || (got > 0 && exp > 0) || (got == 0 && exp == 0);
	t_check(ok, sign_str(exp), fmt("%s (%d)", sign_str(got), got));
}

void	t_mem(const void *got, const void *exp, size_t n)
{
	t_check(memcmp(got, exp, n) == 0, fmt_mem(exp, n), fmt_mem(got, n));
}

/* ---- formatting helpers -------------------------------------------------- */

#define NBUF 16
#define BUFSZ 512

static char	*next_buf(void)
{
	static char	bufs[NBUF][BUFSZ];
	static int	i;

	i = (i + 1) % NBUF;
	return (bufs[i]);
}

static const char	*quote(const char *s, size_t n)
{
	char	*b;
	size_t	j;
	size_t	i;
	char	c;

	b = next_buf();
	j = 0;
	b[j++] = '"';
	i = 0;
	while (i < n && j < BUFSZ - 12)
	{
		c = s[i++];
		if (c == '\n')
			j += sprintf(b + j, "\\n");
		else if (c == '\t')
			j += sprintf(b + j, "\\t");
		else if (c == '\0')
			j += sprintf(b + j, "\\0");
		else if (c == '"' || c == '\\')
			j += sprintf(b + j, "\\%c", c);
		else if ((unsigned char)c < 32 || (unsigned char)c > 126)
			j += sprintf(b + j, "\\x%02x", (unsigned char)c);
		else
			b[j++] = c;
	}
	if (i < n)
		j += sprintf(b + j, "...");
	b[j++] = '"';
	b[j] = '\0';
	return (b);
}

const char	*fmt_str(const char *s)
{
	if (!s)
		return ("NULL");
	return (quote(s, strlen(s)));
}

const char	*fmt_mem(const void *p, size_t n)
{
	if (!p)
		return ("NULL");
	return (quote(p, n));
}

const char	*fmt(const char *format, ...)
{
	va_list	ap;
	char	*b;

	b = next_buf();
	va_start(ap, format);
	vsnprintf(b, BUFSZ, format, ap);
	va_end(ap);
	return (b);
}

const char	*fmt_ptr(const void *p, const void *base, const char *name)
{
	if (!p)
		return ("NULL");
	return (fmt("%s+%ld", name, (long)((const char *)p - (const char *)base)));
}

const char	*fmt_char(int c)
{
	if (c >= 32 && c <= 126)
		return (fmt("'%c' (%d)", c, c));
	return (fmt("%d", c));
}

/* ---- fd capture ---------------------------------------------------------- */

char	*capture_fd(void (*fn)(void *arg, int fd), void *arg)
{
	int		fds[2];
	char	*buf;
	size_t	len;
	ssize_t	r;

	if (pipe(fds) == -1)
		return (NULL);
	fn(arg, fds[1]);
	close(fds[1]);
	buf = calloc(4096, 1);
	len = 0;
	while (buf && len < 4095)
	{
		r = read(fds[0], buf + len, 4095 - len);
		if (r <= 0)
			break ;
		len += (size_t)r;
	}
	close(fds[0]);
	return (buf);
}

/* ---- list helpers (independent of your libft) ---------------------------- */

t_list	*lst_make(int n, const char **contents, int dup)
{
	t_list	*head;
	t_list	**tail;
	int		i;

	head = NULL;
	tail = &head;
	i = 0;
	while (i < n)
	{
		*tail = calloc(1, sizeof(t_list));
		if (dup)
			(*tail)->content = strdup(contents[i]);
		else
			(*tail)->content = (void *)contents[i];
		tail = &(*tail)->next;
		i++;
	}
	return (head);
}

void	lst_free(t_list *lst, int free_content)
{
	t_list	*next;

	while (lst)
	{
		next = lst->next;
		if (free_content)
			free(lst->content);
		free(lst);
		lst = next;
	}
}

const char	*lst_str(t_list *lst)
{
	char	*b;
	size_t	j;
	int		count;

	b = next_buf();
	j = 0;
	j += sprintf(b + j, "[");
	count = 0;
	while (lst && count < 10)
	{
		if (count)
			j += sprintf(b + j, ", ");
		j += snprintf(b + j, BUFSZ - j - 16, "%s", fmt_str(lst->content));
		lst = lst->next;
		count++;
	}
	if (lst)
		j += sprintf(b + j, ", ...");
	sprintf(b + j, "]");
	return (b);
}
