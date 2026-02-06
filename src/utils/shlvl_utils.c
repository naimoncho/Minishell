/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shlvl_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncheniou <ncheniou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 13:10:03 by ncheniou          #+#    #+#             */
/*   Updated: 2025/12/15 13:10:05 by ncheniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	increase_shlvl(t_shell *msh)
{
	t_env	*tmp;
	int		num;
	char	*new;

	tmp = msh->env;
	while (tmp)
	{
		if (!ft_strcmp(tmp->var_name, "SHLVL"))
		{
			num = ft_atoi(tmp->var_value) + 1;
			free(tmp->var_value);
			new = ft_itoa(num);
			tmp->var_value = new;
			return ;
		}
		tmp = tmp->next;
	}
	add_env_pair(&msh->env, "SHLVL", "1");
}

void	decrease_shlvl(t_shell *msh)
{
	t_env	*tmp;
	int		num;
	char	*new;

	tmp = msh->env;
	while (tmp)
	{
		if (!ft_strcmp(tmp->var_name, "SHLVL"))
		{
			num = ft_atoi(tmp->var_value) - 1;
			if (num < 0)
				num = 0;
			free(tmp->var_value);
			new = ft_itoa(num);
			tmp->var_value = new;
			return ;
		}
		tmp = tmp->next;
	}
}
