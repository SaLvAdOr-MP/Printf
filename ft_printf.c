/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaria-r <smaria-r@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 12:52:24 by smaria-r          #+#    #+#             */
/*   Updated: 2026/12/02 19:14:29 by smaria-r         ###   ########.fr       */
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
