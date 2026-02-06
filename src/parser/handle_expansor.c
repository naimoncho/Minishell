/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_expansor.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncheniou <ncheniou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 13:09:16 by ncheniou          #+#    #+#             */
/*   Updated: 2025/12/15 13:09:17 by ncheniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

/*
 * FUNCIÓN 1: Maneja el caso de '$' literal
 *
 * Verifica si '$' debe expandirse o es literal:
 * - "$" al final       → literal
 * - "$ "               → literal
 * - "$123"             → literal (nombre inválido)
 *
 * Retorna: número de caracteres procesados (0 si no es literal)
 */
int	handle_dollar_literal(const char *str, char **result, int i)
{
	char	*tmp;

	if (str[i + 1] == '\0' || str[i + 1] == ' ' || str[i + 1] == '\t')
	{
		tmp = ft_charjoin(*result, '$');
		free(*result);
		*result = tmp;
		return (1);
	}
	if (str[i + 1] != '?' && !ft_isalpha(str[i + 1]) && str[i + 1] != '_')
	{
		tmp = ft_charjoin(*result, '$');
		free(*result);
		*result = tmp;
		return (1);
	}
	return (0);
}

/*
 * FUNCIÓN 2: Expande $? (exit status)
 *
 * Procesa "$?" y lo reemplaza por el exit status.
 *
 * Retorna: número de caracteres procesados (2 para "$?")
 */
int	handle_exit_status(t_shell *msh, char **result)
{
	char	*tmp;
	char	*status_str;

	status_str = expand_exit_status(msh);
	tmp = ft_strjoin(*result, status_str);
	free(*result);
	free(status_str);
	*result = tmp;
	return (2);
}

int	handle_variable_exp(t_shell *msh, const char *str, char **res,
		int i)
{
	char	*tmp;
	char	*var_value;
	char	*var_name;
	int		var_len;

	var_len = get_var_name_len(&str[i + 1]);
	if (var_len == 0)
		return (0);
	var_name = ft_substr(str, i + 1, var_len);
	if (!var_name)
		return (0);
	var_value = get_env_value(msh, var_name);
	if (var_value)
	{
		tmp = ft_strjoin(*res, var_value);
		free(*res);
		*res = tmp;
	}
	free(var_name);
	return (var_len + 1);
}
