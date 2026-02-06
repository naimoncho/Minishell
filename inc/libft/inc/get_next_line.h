/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncheniou <ncheniou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 12:13:57 by ncheniou          #+#    #+#             */
/*   Updated: 2025/12/15 12:13:59 by ncheniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

/*════════════════════════════ [  LIBS ] ═════════════════════════════════════*/
# include "./libft.h"
# include <stddef.h>

/*════════════════════════════ [  MACROS ] ═══════════════════════════════════*/
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

/*═════════════════════════ [  FUNCTIONS ] ═══════════════════════════════════*/

char	*get_next_line(int fd);
int		ft_strlen_gnl(char *s);
char	*ft_strchr_gnl(char *s, int c);
void	*ft_calloc_gnl(size_t count, size_t size);
char	*ft_strjoin_gnl(char *s1, char *s2);

#endif
