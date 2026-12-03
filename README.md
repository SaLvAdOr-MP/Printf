*This project has been created as part of the 42 curriculum by smaria-r.*

# ft_printf

## Description

`ft_printf` is a re-implementation of a subset of the C library function `printf()`.
The goal of the project is to learn how **variadic functions** work in C
(`<stdarg.h>`) and to build a small, well-structured and extensible formatting
engine on top of them.

The project builds a static library, `libftprintf.a`, that exposes:

```c
int	ft_printf(const char *format, ...);
```

### Supported conversions

| Conversion | Output                                      |
|------------|---------------------------------------------|
| `%c`       | a single character                          |
| `%s`       | a string (`(null)` if the pointer is NULL)  |
| `%p`       | a pointer in hexadecimal, prefixed by `0x` (`(nil)` if NULL) |
| `%d`, `%i` | a signed decimal integer                    |
| `%u`       | an unsigned decimal integer                 |
| `%x`       | an unsigned integer in lowercase hexadecimal |
| `%X`       | an unsigned integer in uppercase hexadecimal |
| `%%`       | a percent sign                              |

The return value is the number of characters written, like the original
`printf()`. No buffer management is implemented: every piece of output is
sent straight to standard output with `write()`.

### Project structure

| File             | Content                                                       |
|------------------|---------------------------------------------------------------|
| `ft_printf.c`    | `ft_printf()` (main loop) and `print_format()` (dispatcher)   |
| `ft_print_util.c`| output helpers: `ft_putchar`, `ft_putstr`, `ft_sign_check`, `ft_putnbr_base`, `ft_putptr` |
| `ft_printf.h`    | prototypes and includes                                       |
| `libft/`         | my libft (only `ft_strlen` is used)                           |
| `Makefile`       | builds `libftprintf.a`                                        |

## Instructions

### Compilation

```sh
make        # builds libft, then libftprintf.a at the root of the repository
make clean  # removes object files (including libft's)
make fclean # removes object files and the libraries
make re     # fclean + all
```

The library is built with `cc -Wall -Wextra -Werror` and archived with `ar`.
`libftprintf.a` also contains the objects of libft, so it can be linked on
its own.

### Usage

```c
#include "ft_printf.h"

int	main(void)
{
	int	len;

	len = ft_printf("Hello %s, you scored %d%%\n", "Alice", 95);
	ft_printf("printed %d characters\n", len);
	return (0);
}
```

```sh
cc -I. main.c libftprintf.a -o demo
./demo
```

## Algorithm and data structures

### 1. Main loop (`ft_printf`)

The format string is walked once, character by character (O(n)):

- A normal character is written directly and counted.
- A `%` that is followed by another character hands that character to
  `print_format()`, then the pointer moves past it.
- The pointer only moves in one place (the end of the loop), and a `%` that is
  the last character of the string is treated as a normal character, so the
  loop can never step over the terminating `'\0'`.

`va_start` / `va_end` surround the loop, and each conversion reads its
argument exactly once with `va_arg` using the type that the caller really
passed.

### 2. Dispatcher (`print_format`)

A chain of `if / else if` maps the conversion character to a handler and
returns the number of characters written. This keeps the format parsing
(`ft_printf`) separate from the output logic, so a new conversion only needs a
new branch and a new helper. Arguments are read with the right type for each
conversion: `int` for `%c`, `%d`, `%i`; `char *` for `%s`; `unsigned int` for
`%u`, `%x`, `%X`; `void *` for `%p`.

### 3. Numbers: one function for every base (`ft_putnbr_base`)

All numeric conversions share a single recursive function:

```c
int	ft_putnbr_base(unsigned long n, int base, char type);
```

- The last digit is `n % base`, and the remaining digits are `n / base`.
  Printing the quotient **first** (recursion) and the digit **after** makes the
  digits come out in the right order without a buffer or any `malloc`.
- The digit is taken from a lookup string (`"0123456789abcdef"`, or its
  uppercase version when `type == 'X'`).
- The recursion depth is at most 20 (digits of a 64-bit number in base 10).
- The function returns the number of characters written, and the callers add
  it to their own total.

**Why `unsigned long`?** It is wide enough to hold every `unsigned int`
(`%u`, `%x`, `%X`), the magnitude of every `int` (including `INT_MIN`), and a
64-bit pointer (`%p`), so one function serves all of them and the function never
has to deal with negative numbers.

### 4. Negative numbers (`%d`, `%i`)

The sign is handled **before** calling `ft_putnbr_base`: `ft_sign_check`
prints the `-` once, and the magnitude is passed down as
`(long)value * -1`. The cast comes *before* the multiplication so the
operation is done in 64 bits. Doing it in `int` would overflow for `INT_MIN`
(`-(-2147483648)` does not fit in 32 bits). The `-` is counted in the total.

### 5. Pointers (`%p`)

A NULL pointer prints `(nil)` (the behaviour of glibc, the library the output
is compared against). Otherwise `0x` is printed and the address is converted
to an unsigned number and printed in lowercase hexadecimal with the same
`ft_putnbr_base`.

### 6. Design decisions on undefined behaviour

- An unsupported conversion after `%` (for example `%y`) prints nothing and
  the character is consumed. The C standard leaves this undefined, and the
  program never crashes or reads past the end of the string.
- A `%` at the very end of the format is printed as a normal character.
- `ft_printf(NULL)` returns `-1`.
- The return values of `write()` are added to the total without special error
  handling.

## Resources

### References

- `man 3 stdarg`, `man 3 printf`, `man 2 write`, `man 1 ar`
- GNU Make manual: <https://www.gnu.org/software/make/manual/>
- *The C Programming Language*, Kernighan & Ritchie (variable argument lists)
- The 42 Norm and the subject for ft_printf (version 12.1)

### Use of AI

AI (Claude) was used as a learning aid, not to write the implementation:

- **Concepts:** explaining variadic functions, `va_list` and the default
  argument promotions, number base conversion, signed/unsigned types and the
  `INT_MIN` overflow, and how Makefile rules and timestamps work.
- **Debugging guidance:** pointing out where to look when something misbehaved
  (reading an argument twice with `va_arg`, the missing count of the minus sign,
  the overflow when negating `INT_MIN`, and a Makefile `clean` rule that deleted
  source files). The fixes were written by me.
- **Code review:** checking my code against the Norm and the subject
  requirements and suggesting edge cases to test.
- **Testing:** generating a test file that compares the output and the return
  value of `ft_printf` with the real `printf`. This test code is not part of
  the submitted project.
- **Documentation:** a first draft of this README, which I reviewed and
  adapted.