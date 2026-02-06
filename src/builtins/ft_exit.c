/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_exit.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncheniou <ncheniou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 13:08:08 by ncheniou          #+#    #+#             */
/*   Updated: 2025/12/15 13:08:09 by ncheniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_exit(t_shell *msh, char **cmd)
{
	int	exit_code;

	exit_code = 0;
	if (cmd[1])
		exit_code = ft_atoi(cmd[1]);
	else
		exit_code = msh->exit_status;
	ft_putstr_fd("exit\n", 1);
	free_env(msh->env);
	exit(exit_code);
}
