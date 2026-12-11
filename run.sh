#! /bin/bash

RED=$'\033[31m'
GREEN=$'\033[32m'
RESET_COLOR=$'\033[0m'
LIBFT_DIR="../"
EXP_FILES="	\
Makefile	\
README.md	\
ft_atoi.c	\
ft_bzero.c	\
ft_calloc.c	\
ft_isalnum.c	\
ft_isalpha.c	\
ft_isascii.c	\
ft_isdigit.c	\
ft_isprint.c	\
ft_itoa.c	\
ft_lstadd_back.c	\
ft_lstadd_front.c	\
ft_lstclear.c	\
ft_lstdelone.c	\
ft_lstiter.c	\
ft_lstlast.c	\
ft_lstmap.c	\
ft_lstnew.c	\
ft_lstsize.c	\
ft_memchr.c	\
ft_memcmp.c	\
ft_memcpy.c	\
ft_memmove.c	\
ft_memset.c	\
ft_putchar_fd.c	\
ft_putendl_fd.c	\
ft_putnbr_fd.c	\
ft_putstr_fd.c	\
ft_split.c	\
ft_strchr.c	\
ft_strdup.c	\
ft_striteri.c	\
ft_strjoin.c	\
ft_strlcat.c	\
ft_strlcpy.c	\
ft_strlen.c	\
ft_strmapi.c	\
ft_strncmp.c	\
ft_strnstr.c	\
ft_strrchr.c	\
ft_strtrim.c	\
ft_substr.c	\
ft_tolower.c	\
ft_toupper.c	\
libft.h	\
"

print()
{
	local col=$RED
	[ "$4" = "OK" ] && col="$GREEN"
	printf " %-50s%s%3s / %-3s%s %s%s%s\n" "$1" "$col" "$2" "$3" "$RESET_COLOR" "$col" "$4" "$RESET_COLOR"
}

check_make()
{
	local ret_val="FAILED"
	[ "$1" = "0" ] && ret_val="OK"
	echo "${ret_val}"
}

check_errors()
{
	if [ "$1" = "0" ]; then
		echo "1";
	else echo "0";
	fi
}
#intro
clear
bash panda.sh
clear
#test make
printf "Check Makefile\n"
make -s -C "$LIBFT_DIR" all 1>/dev/null 2>&1
ERROR=$?
print "all" "$(check_errors "$ERROR")" "1" "$(check_make "$ERROR")"
make -s -C "$LIBFT_DIR" clean 1>/dev/null 2>&1
ERROR=$?
print "clean" "$(check_errors "$ERROR")" "1" "$(check_make "$ERROR")"
make -s -C "$LIBFT_DIR" fclean 1>/dev/null 2>&1
ERROR=$?
print "fclean" "$(check_errors "$ERROR")" "1" "$(check_make "$ERROR")"
make -s -C "$LIBFT_DIR" re 1>/dev/null 2>&1
ERROR=$?
print "re" "$(check_errors "$ERROR")" "1" "$(check_make "$ERROR")"
#check for forbidden functions
printf "\nChecks for forbidden functions\n"
FUNCS=""
if [ -s "$LIBFT_DIR""libft.a" ]; then
	FUNCS=$(nm -uj "$LIBFT_DIR""libft.a" | grep -vE "ft_[a-zA-Z_]*|malloc|write|free");
fi
print "Forbidden functions detected" "$(if [ -z "$FUNCS" ]; then echo "0"; else echo "1"; fi)" "?" "$(if [ -z "$FUNCS" ]; then echo "OK"; else echo "FAILED"; fi)"
if [ ! -z "$FUNCS" ]; then
	printf "%sforbidden functions are: %s%s\n" "$RED" "$FUNCS" "$RESET_COLOR"
fi

#checking git
printf "\nCheck your files\n"
CNT=0
TOTAL="$(echo "$EXP_FILES" | wc -w)"
# $1 current files
file_count()
{
	for f in $EXP_FILES; do
		if grep -qx "$f" <<< "$1"; then
			((CNT++));
		fi
	done
}
file_error()
{
	for f in $EXP_FILES; do
		if ! grep -qx "$f" <<< "$1"; then
			printf "%sFile $f not found.%s\n" "$RED" "$RESET_COLOR"
		fi
	done
}
CUR_FILES1="$(find $LIBFT_DIR -maxdepth 1 -regex '^../\(ft_[a-zA-Z_]*\.c$\|README.md$\|libft.h\|Makefile\)' -printf '%P\n' | sort )"
file_count "$CUR_FILES1"
print "Files in your project" "$CNT" "$TOTAL" "$(if [ "$CNT" = "$TOTAL" ]; then echo "OK"; else echo "FAILED";fi)"
file_error "$CUR_FILES1"

CNT=0
CUR_FILES2=$(git -C ../ ls-files)
file_count "$CUR_FILES2"
print "Mandatory files in your repo" "$CNT" "$TOTAL" "$(if [ "$CNT" = "$TOTAL" ]; then echo "OK"; else echo "FAILED";fi)"
file_error "$CUR_FILES2"

TOTAL_FILES="$(git -C ../ ls-files | wc -w)"
print "Total files in your repo" "$TOTAL_FILES" "46" "$(if [ "$TOTAL_FILES" = "46" ]; then echo "OK"; else echo "FAILED";fi)"

CNT=0
file_count "$(git -C ../ diff-files --name-only)"
print "Files not up to date in repo" "$CNT" "$TOTAL" "$(if [ "$CNT" = "0" ]; then echo "OK"; else echo "FAILED";fi)"

# regular tests
printf "\nCheck ft functions\n"
make re 1>/dev/null 2>&1
for prog in bin/test_*; do
	"$prog"
done

printf "\nError check with valgrind\n"
printf "If found, make manual check.\n"
for prog in bin/test_*; do
	valgrind -q --leak-check=full --errors-for-leak-kinds=all --error-exitcode=42 "$prog" 1>/dev/null 2>&1
	RET=$?
	print "$prog" "$(if [ "$RET" = "42" ]; then echo "0"; else echo "1"; fi)" "?" "$(if [ ! "$RET" = "42" ]; then echo "OK"; else echo "FAILED"; fi)"
done

printf "\nExtended Tests\n"
CFLAGS="-fsanitize=address,undefined -fno-sanitize-recover=undefined -g" make -s -C "$LIBFT_DIR" re 1>/dev/null 2>&1
CFLAGS="-fsanitize=address,undefined -fno-sanitize-recover=undefined" make -s re 1>/dev/null 2>&1
for prog in bin/test_*; do
	"$prog"
done

PROJ="$(basename "$(pwd)")"
grep -qx "$PROJ" "$LIBFT_DIR".gitignore || echo "$PROJ" >> "$LIBFT_DIR.gitignore"

make -s -C "$LIBFT_DIR" re 1>/dev/null 2>&1
make -s -C "$LIBFT_DIR" clean 1>/dev/null 2>&1
make -s clean 1>/dev/null 2>&1
printf "\nDo you want even more tests? These tests are from ylam21/42_libft_Tester\n"
read -rp "[y/n] " answer
if [ "$answer" = "y" ]; then
	if [ ! -d "../ylam21" ]; then
	   git clone https://github.com/ylam21/42_Libft_Tester.git ../ylam21
	   sed -i 's/-Werror/& -Wno-error=discarded-qualifiers/' ../ylam21/build.sh
	   sed -i 's/^\(\s*\)pthread_join(/\1if (threads[thread_index]) pthread_join(/' ../ylam21/source/tester/tester.c
	   rm -f ../ylam21/tester.o
	fi
	(cd ../ylam21 && bash build.sh ../libft.a && ./tester)
else
	bash anim.sh
	exit 0
fi

printf "\nDo you want more tests? It will include the Tripouille/libftTester\n"
read -rp "Are you sure? ;) [y/n] " answer
if [ "$answer" = "y" ]; then
	if [ ! -d "../tripouille" ]; then
		git clone https://github.com/Tripouille/libftTester.git ../tripouille
	fi
	make -C "../tripouille/" m
	ERROR="$?"
	if [ ! "$ERROR" = 0 ]; then
		rm -rf ../tripouille
	fi
	grep -qx "tripouille" "$LIBFT_DIR".gitignore || echo "tripouille" >> "$LIBFT_DIR".gitignore
else
	bash anim.sh
	exit 0
fi
