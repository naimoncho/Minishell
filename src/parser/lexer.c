/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncheniou <ncheniou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 13:09:41 by ncheniou          #+#    #+#             */
/*   Updated: 2025/12/15 13:09:42 by ncheniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

/*
 * Lee un solo caracter en buff, ampliando si es necesario.
 * NOTA: buff es puntero al buffer (char **), cap es el tamaño actual (size_t *).
 */
static int	read_single_char(const char **str, char **buff, size_t *sizes)
{
	size_t	new_cap;

	if (sizes[0] + 1 >= sizes[1])
	{
		new_cap = sizes[1] * 2;
		*buff = realloc(*buff, new_cap);
		if (!*buff)
			return (0);
		sizes[1] = new_cap;
	}
	if (**str == '\\' && *(*str + 1))
		(*str)++;
	(*buff)[sizes[0]++] = *(*str)++;
	return (1);
}

/*
 * Lee contenido entre comillas. Devuelve 1 si cierra la comilla correctamente.
 * No hace doble escritura: read_single_char ya escribe y avanza el puntero.
 */
static int	read_quoted_content(const char **str, char **buff, size_t *sizes,
		int *quote_flag)
{
	char	quote_char;

	if (!str || !*str)
		return (0);
	quote_char = **str;
	if (quote_char == '\'')
		*quote_flag = 1;
	else if (quote_char == '"')
		*quote_flag = 2;
	if (!read_single_char(str, buff, sizes))
		return (0);
	while (**str && **str != quote_char)
	{
		if (!read_single_char(str, buff, sizes))
			return (0);
	}
	if (**str == quote_char)
	{
		if (!read_single_char(str, buff, sizes))
			return (0);
		return (1);
	}
	ft_putendl_fd("minishell: syntax error: unclosed quote", STDERR_FILENO);
	return (0);
}

static t_info	init_word_info(void)
{
	t_info	result;

	result.content = malloc(64);
	result.quote_type = 0;
	if (!result.content)
	{
		result.content = NULL;
		result.quote_type = 0;
	}
	return (result);
}

static int	read_token(const char **str, char **buff, size_t *sizes,
		t_info *result)
{
	if (**str == '\'' || **str == '\"')
	{
		if (!read_quoted_content(str, buff, sizes, &result->quote_type))
			return (0);
	}
	else
	{
		if (!read_single_char(str, buff, sizes))
			return (0);
	}
	return (1);
}

t_info	word_read_quotes(const char **str)
{
	const char	*s;
	size_t		sizes[2];
	t_info		result;

	if (!str || !*str)
		return ((t_info){NULL, 0});
	s = *str;
	sizes[1] = 64;
	sizes[0] = 0;
	result = init_word_info();
	if (!result.content)
		return (result);
	while (*s && !isspace((unsigned char)*s) && *s != '|' && *s != '<'
		&& *s != '>')
	{
		if (!read_token(&s, &result.content, sizes, &result))
			return (free(result.content), (t_info){NULL, 0});
	}
	result.content[sizes[0]] = '\0';
	*str = s;
	return (result);
}
