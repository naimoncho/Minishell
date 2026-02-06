/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_pwd.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncheniou <ncheniou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 13:08:11 by ncheniou          #+#    #+#             */
/*   Updated: 2025/12/15 13:18:24 by ncheniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

int	check_flags_pwd(char **cmd)
{
	int	i;

	i = 1;
	while (cmd[i])
	{
		if (cmd[i][0] == '-' || cmd[i][1] != '\0')
		{
			ft_putstr_fd("minishell: pwd: invalid option\n", 2);
			return (1);
		}
		i++;
	}
	return (0);
}

void	ft_pwd(t_shell *msh)
{
	char	cwd[PATH_MAX];

	if (check_flags_pwd(msh->cmd_args))
	{
		msh->exit_status = 1;
		return ;
	}
	if (getcwd(cwd, sizeof(cwd)) != NULL)
	{
		ft_putstr_fd(cwd, 1);
		ft_putstr_fd("\n", 1);
		msh->exit_status = 0;
	}
	else
	{
		perror("minishell: pwd");
		msh->exit_status = 1;
	}
}
