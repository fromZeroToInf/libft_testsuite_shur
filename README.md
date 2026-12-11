![panda](panda.png)
# libft_testsuite_shur

A test suite for the 42 project **libft** (Linux).
Besides function tests, it checks your Makefile, forbidden functions and your git repository.
Optionally it also runs the testers from ylam21 and Tripouille.

## Usage

Clone the tester into the root of your libft repository and run it from there:

```sh
cd path/to/your/libft
git clone https://github.com/fromZeroToInf/libft_testsuite_shur.git
cd libft_testsuite_shur
bash run.sh
```

Requirements: `cc`, `make`, `git`, `valgrind`.
The tester adds its own folder name to your libft `.gitignore`, so it is not submitted by accident.

## What is tested

### Function tests

| Test | Checks |
|---|---|
| ft_* functions | all 43 functions, edge cases, compared with libc or fixed values |

### Additional checks

| Test | Checks |
|---|---|
| Makefile | rules `all`, `clean`, `fclean`, `re` work |
| Forbidden functions | only `malloc`, `free`, `write` used (`nm`) |
| Files in your project | all required files exist |
| Mandatory files in your repo | all required files tracked by git |
| Total files in your repo | no extra files in git |
| Files not up to date | no uncommitted changes |
| Valgrind | memory leaks, invalid memory access |
| Extended tests | buffer overflows, use after free, undefined behaviour (ASan, UBSan) |

### Optional testers

| Test | Checks |
|---|---|
| ylam21/42_Libft_Tester | 500+ additional function tests |
| Tripouille/libftTester | additional function tests |

Both are cloned only if you answer `y`.

## License

MIT
