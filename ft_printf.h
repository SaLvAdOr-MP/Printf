/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaria-r <smaria-r@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 10:35:37 by smaria-r          #+#    #+#             */
/*   Updated: 2026/12/01 12:26:06 by smaria-r         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <stdarg.h>
# include "libft/libft.h"
# include <limits.h>

int ft_printf(const char *format, ...);
int print_format(char format, va_list args);
int ft_putchar(char c);
int	ft_sign_check(int n);
int ft_putstr(char *s);
int ft_putnbr_base(unsigned long n, int base, char type);
int ft_putptr(void *ptr);

# endif