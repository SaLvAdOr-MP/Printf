/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaria-r <smaria-r@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 12:52:24 by smaria-r          #+#    #+#             */
/*   Updated: 2026/12/03 12:57:08 by smaria-r         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	print_format(char format, va_list args)
{
	if (format == 'c')
		return (ft_putchar(va_arg(args, int)));
	if (format == 's')
		return (ft_putstr(va_arg(args, char *)));
	if (format == 'd' || format == 'i')
		return (ft_sign_check(va_arg(args, int)));
	if (format == 'u')
		return (ft_putnbr_base(va_arg(args, unsigned int), 10, format));
	if (format == 'x' || format == 'X')
		return (ft_putnbr_base(va_arg(args, unsigned int), 16, format));
	if (format == 'p')
		return (ft_putptr(va_arg(args, void *)));
	if (format == '%')
		return (write(1, "%", 1));
	return (0);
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
		if (count == -1)
		{
			va_end(args);
			return (-1);
		}
		format++;
	}
	va_end(args);
	return (count);
}
