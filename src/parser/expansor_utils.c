/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansor_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncheniou <ncheniou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 13:09:09 by ncheniou          #+#    #+#             */
/*   Updated: 2025/12/15 13:09:10 by ncheniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

/*
Busca una variable en el entorno y devuelve su valor.
Si no existe, devuelve NULL.
 */
char	*get_env_value(t_shell *msh, const char *var_name)
{
	t_env	*tmp;

	tmp = msh->env;
	while (tmp)
	{
		if (ft_strcmp(tmp->var_name, var_name) == 0)
			return (tmp->var_value);
		tmp = tmp->next;
	}
	return (NULL);
}

/* Expande $? al último exit status. */
char	*expand_exit_status(t_shell *msh)
{
	return (ft_itoa(msh->exit_status));
}

/*
Extrae el nombre de variable desde str.
Por ejemplo: "$USER" → "USER", "$VAR_2" → "VAR_2"
Válido: [A-Za-z_][A-Za-z0-9_]*
 */
int	get_var_name_len(const char *str)
{
	int	len;

	len = 0;
	if (ft_isalpha(str[len]) || str[len] == '_')
		len++;
	else
		return (0);
	while (str[len] && (ft_isalnum(str[len]) || str[len] == '_'))
		len++;
	return (len);
}

char	*ft_charjoin(const char *s, char c)
{
	char	*result;
	int		len;
	int		i;

	if (!s)
		len = 0;
	else
		len = ft_strlen(s);
	result = malloc(len + 2);
	if (!result)
		return (NULL);
	i = 0;
	while (i < len)
	{
		result[i] = s[i];
		i++;
	}
	result[i] = c;
	result[i + 1] = '\0';
	return (result);
}
