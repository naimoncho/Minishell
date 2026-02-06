/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_ltoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncheniou <ncheniou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 12:25:00 by ncheniou          #+#    #+#             */
/*   Updated: 2025/12/15 12:25:01 by ncheniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/libft.h"

static size_t	len_sl(long long nl)
{
	size_t	len;

	len = 0;
	if (nl <= 0)
		len++;
	while (nl != 0)
	{
		len++;
		nl /= 10;
	}
	return (len);
}

char	*ft_sltoa(long long nl)
{
	char	*str;
	size_t	len;

	len = len_sl(nl);
	str = (char *)malloc(sizeof(char) * (len + 1));
	if (!str)
		return (NULL);
	if (nl < 0)
	{
		str[0] = '-';
		nl *= -1;
	}
	str[len] = 0;
	str[--len] = (nl % 10) + '0';
	nl /= 10;
	while (nl != 0 && len--)
	{
		str[len] = (nl % 10) + '0';
		nl /= 10;
	}
	return (str);
}

/*---------------------------  ft_ultoa  -------------------------------------*/
static size_t	len_ul(unsigned long long un)
{
	size_t	len;

	len = 0;
	if (un == 0)
		len++;
	while (un != 0)
	{
		len++;
		un /= 10;
	}
	return (len);
}

/**
 * Convierte un número sin signo largo en una cadena de caracteres.
 *
 * Esta función convierte un número sin signo largo 'un' en una cadena de
 * caracteres y la devuelve como resultado.
 *
 * @param un El número sin signo largo que se va a convertir en una cadena de
 *           caracteres.
 * @return Puntero a la cadena de caracteres resultante o NULL en caso de error.
 */
char	*ft_ultoa(unsigned long long un)
{
	char	*str;
	size_t	len;

	len = len_ul(un);
	str = (char *)malloc(sizeof(char) * (len + 1));
	if (!str)
		return (NULL);
	str[len] = 0;
	str[--len] = (un % 10) + '0';
	un /= 10;
	while (un != 0 && len--)
	{
		str[len] = (un % 10) + '0';
		un /= 10;
	}
	return (str);
}
