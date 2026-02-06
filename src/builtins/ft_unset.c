/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_unset.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncheniou <ncheniou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 13:08:14 by ncheniou          #+#    #+#             */
/*   Updated: 2025/12/15 13:08:15 by ncheniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	unset_env_var(t_shell *msh, char *var_name)
{
	t_env	*current;
	t_env	*prev;

	current = msh->env;
	prev = NULL;
	while (current)
	{
		if (ft_strcmp(current->var_name, var_name) == 0)
		{
			if (prev)
				prev->next = current->next;
			else
				msh->env = current->next;
			free(current->var_name);
			free(current->var_value);
			free(current);
			return ;
		}
		prev = current;
		current = current->next;
	}
}

void	ft_unset(t_shell *msh, char **cmd)
{
	int	i;

	i = 1;
	while (cmd[i])
	{
		unset_env_var(msh, cmd[i]);
		i++;
	}
}
