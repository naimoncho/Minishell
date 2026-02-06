/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncheniou <ncheniou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 13:09:12 by ncheniou          #+#    #+#             */
/*   Updated: 2025/12/15 13:09:15 by ncheniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	process_expannsion(t_shell *msh, const char *str, char **result,
		int i)
{
	int	advance;

	advance = handle_dollar_literal(str, result, i);
	if (advance > 0)
		return (advance);
	if (str[i + 1] == '?')
	{
		advance = handle_exit_status(msh, result);
		return (advance);
	}
	advance = handle_variable_exp(msh, str, result, i);
	if (advance > 0)
		return (advance);
	return (0);
}

static void	append_literal_char(char **result, char c, int *i)
{
	char	*tmp;

	tmp = ft_charjoin(*result, c);
	free(*result);
	*result = tmp;
	(*i)++;
}

static void	process_dollar_sign(t_shell *msh, const char *str, char **result,
		int *i)
{
	char	*tmp;
	int		advance;

	advance = process_expannsion(msh, str, result, *i);
	if (advance > 0)
		*i += advance;
	else
	{
		tmp = ft_charjoin(*result, '$');
		free(*result);
		*result = tmp;
		(*i)++;
	}
}

char	*expand_variables(t_shell *msh, const char *str, int in_single_quotes)
{
	char	*result;
	int		i;

	if (in_single_quotes)
		return (ft_strdup(str));
	result = ft_strdup("");
	if (!result)
		return (NULL);
	i = 0;
	while (str[i])
	{
		if (str[i] != '$')
			append_literal_char(&result, str[i], &i);
		else
			process_dollar_sign(msh, str, &result, &i);
	}
	return (result);
}
