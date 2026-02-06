/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_env.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncheniou <ncheniou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 13:08:05 by ncheniou          #+#    #+#             */
/*   Updated: 2025/12/15 13:08:06 by ncheniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_env(t_shell *msh)
{
	t_env	*current;

	current = msh->env;
	while (current)
	{
		if (current->var_value)
		{
			ft_putstr_fd(current->var_name, 1);
			ft_putstr_fd("=", 1);
			ft_putendl_fd(current->var_value, 1);
		}
		current = current->next;
	}
}
