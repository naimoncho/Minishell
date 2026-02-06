/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strldup.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncheniou <ncheniou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 12:40:24 by ncheniou          #+#    #+#             */
/*   Updated: 2025/12/15 12:40:26 by ncheniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/libft.h"

char	*ft_strldup(const char *str, size_t len)
{
	size_t	actual_len;
	size_t	copy_len;
	char	*new_str;

	if (str == NULL)
		return (NULL);
	actual_len = ft_strlen(str);
	if (len < actual_len)
		copy_len = len;
	else
		copy_len = actual_len;
	new_str = (char *)malloc(copy_len + 1);
	if (new_str == NULL)
		return (NULL);
	ft_strlcpy(new_str, str, copy_len);
	new_str[copy_len] = '\0';
	return (new_str);
}
