/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_export.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncheniou <ncheniou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 13:07:12 by ncheniou          #+#    #+#             */
/*   Updated: 2025/12/15 14:37:01 by ncheniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	print_export_error(char *arg, char *key, char *val)
{
	ft_putstr_fd("minishell: export: `", 2);
	ft_putstr_fd(arg, 2);
	ft_putstr_fd("': not a valid identifier\n", 2);
	if (key)
		free(key);
	if (val)
		free(val);
}

void	get_export_key_value(char *arg, char **key, char **val)
{
	char	*eq;

	*key = NULL;
	*val = NULL;
	eq = ft_strchr(arg, '=');
	if (eq)
	{
		*key = ft_substr(arg, 0, eq - arg);
		*val = ft_strdup(eq + 1);
	}
	else
		*key = ft_strdup(arg);
}

int	ft_export(t_shell *msh, char **args)
{
	int	i;

	i = 1;
	if (!args[1])
	{
		print_sorted_env(msh->env);
		msh->exit_status = 0;
		return (0);
	}
	while (args[i])
	{
		export_set_var(&msh->env, args[i]);
		i++;
	}
	msh->exit_status = 0;
	return (0);
}
