/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_util.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaria-r <smaria-r@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 12:53:52 by smaria-r          #+#    #+#             */
/*   Updated: 2026/12/03 13:13:18 by smaria-r         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putchar(char c)
{
	return (write(1, &c, 1));
}

int	ft_putstr(char *s)
{
	if (s == NULL)
		return (write(1, "(null)", 6));
	return (write(1, s, ft_strlen(s)));
}

int	ft_sign_check(int n)
{
	int	count;

	count = 0;
	if (n < 0)
	{
		if (write (1, "-", 1) == -1)
			return (-1);
		count += ft_putnbr_base((long)n * -1, 10, 0);
		if (count == -1)
			return (-1);
		return (count + 1);
	}
	return (ft_putnbr_base(n, 10, 0));
}

int	ft_putnbr_base(unsigned long n, int base, char type)
{
	char	nb;
	char	*str;
	int		count;

	str = "0123456789abcdef";
	count = 0;
	if ((n / base) != 0)
		count += ft_putnbr_base((n / base), base, type);
	if (type == 'X')
		str = "0123456789ABCDEF";
	nb = ((str[n % base]));
	if (write (1, &nb, 1) == -1)
		return (-1);
	return (count + 1);
}

int	ft_putptr(void *ptr)
{
	int	count;

	count = 0;
	if (ptr == NULL)
		return (write(1, "(nil)", 5));
	if (ft_putstr("0x") == -1)
		return (-1);
	count += ft_putnbr_base((long)ptr, 16, 0);
	return (count + 2);
}
