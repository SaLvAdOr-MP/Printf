/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaria-r <smaria-r@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 12:52:24 by smaria-r          #+#    #+#             */
/*   Updated: 2026/12/01 13:01:10 by smaria-r         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	print_format(char format, va_list args)
{
	int	count;
	int	valdi;

	count = 0;
	if (format == 'c')
		count += ft_putchar(va_arg(args, int));
	else if (format == 's')
		count += ft_putstr(va_arg(args, char *));
	else if (format == 'd' || format == 'i')
	{
		valdi = va_arg(args, int);
		if (ft_sign_check(valdi) > 0)
			count += ft_putnbr_base((long)valdi * -1, 10, format) + 1;
		else
			count += ft_putnbr_base(valdi, 10, format);
	}
	else if (format == 'u')
		count += ft_putnbr_base(va_arg(args, unsigned int), 10, format);
	else if (format == 'x' || format == 'X')
		count += ft_putnbr_base(va_arg(args, unsigned int), 16, format);
	else if (format == 'p')
		count += ft_putptr(va_arg(args, void *));
	else if (format == '%')
		count += write(1, "%", 1);
	return (count);
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		count;

	if (!format)
		return (-1);
	count = 0;
	va_start(args, format);
	while (*format)
	{
		if (*format == '%' && format[1])
			count += print_format(*(++format), args);
		else
			count += write(1, format, 1);
		format++;
	}
	va_end(args);
	return (count);
}

// int	main(void)
// {
// 	int		size;
// 	char	*null_str;
// 	void	*null_ptr;
// 	int		x;

// 	setbuf(stdout, NULL);
// 	null_str = NULL;
// 	null_ptr = NULL;
// 	x = 42;

// 	/* %d / %i */
// 	size = ft_printf("d|i: %d|%i", 0, 0);
// 	ft_printf("\nsize: %d\n", size);
// 	size = printf("d|i: %d|%i", 0, 0);
// 	printf("\nsize: %d\n", size);
// 	size = ft_printf("d|i: %d|%i", INT_MAX, INT_MIN);
// 	ft_printf("\nsize: %d\n", size);
// 	size = printf("d|i: %d|%i", INT_MAX, INT_MIN);
// 	printf("\nsize: %d\n", size);
// 	size = ft_printf("d|i: %d", -563754);
// 	ft_printf("\nsize: %d\n", size);
// 	size = printf("d|i: %d", -563754);
// 	printf("\nsize: %d\n", size);
// 	printf("\n");

// 	/* %u */
// 	size = ft_printf("u: %u|%u", 0, 4294967295u);
// 	ft_printf("\nsize: %d\n", size);
// 	size = printf("u: %u|%u", 0, 4294967295u);
// 	printf("\nsize: %d\n", size);
// 	size = ft_printf("u: %u", -1);
// 	ft_printf("\nsize: %d\n", size);
// 	size = printf("u: %u", -1);
// 	printf("\nsize: %d\n", size);
// 	printf("\n");

// 	/* %x / %X */
// 	size = ft_printf("x: %x|%X|%x|%x", 0, 255, 4096, -1);
// 	ft_printf("\nsize: %d\n", size);
// 	size = printf("x: %x|%X|%x|%x", 0, 255, 4096, -1);
// 	printf("\nsize: %d\n", size);
// 	size = ft_printf("X: %X|%X", 3735928559u, UINT_MAX);
// 	ft_printf("\nsize: %d\n", size);
// 	size = printf("X: %X|%X", 3735928559u, UINT_MAX);
// 	printf("\nsize: %d\n", size);
// 	printf("\n");

// 	/* %c / %s */
// 	size = ft_printf("c: %c|%c|%c", 'A', ' ', '0');
// 	ft_printf("\nsize: %d\n", size);
// 	size = printf("c: %c|%c|%c", 'A', ' ', '0');
// 	printf("\nsize: %d\n", size);
// 	size = ft_printf("s: %s|%s|%s", "Alice", "", null_str);
// 	ft_printf("\nsize: %d\n", size);
// 	size = printf("s: %s|%s|%s", "Alice", "", null_str);
// 	printf("\nsize: %d\n", size);
// 	printf("\n");

// 	/* %% and mixed */
// 	size = ft_printf("%%|%%%%|100%%");
// 	ft_printf("\nsize: %d\n", size);
// 	size = printf("%%|%%%%|100%%");
// 	printf("\nsize: %d\n", size);
// 	size = ft_printf("Hello %s, score %d%% (%x)", "Alice", 95, 95);
// 	ft_printf("\nsize: %d\n", size);
// 	size = printf("Hello %s, score %d%% (%x)", "Alice", 95, 95);
// 	printf("\nsize: %d\n", size);
// 	printf("\n");

// 	/* %p, enable once implemented */
// 	size = ft_printf("p: %p|%p", &x, null_ptr);
// 	ft_printf("\nsize: %d\n", size);
// 	size = printf("p: %p|%p", &x, null_ptr);
// 	printf("\nsize: %d\n", size);
// 	size = ft_printf("p: %p", (void *)-1);
// 	ft_printf("\nsize: %d\n", size);
// 	size = printf("p: %p", (void *)-1);
// 	printf("\nsize: %d\n", size);

// 	return (0);
// }