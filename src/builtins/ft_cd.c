/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cd.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncheniou <ncheniou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 13:07:16 by ncheniou          #+#    #+#             */
/*   Updated: 2025/12/15 13:07:17 by ncheniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	update_pwd_vars(t_shell *msh, char *oldpwd)
{
	char	cwd[PATH_MAX];

	if (getcwd(cwd, sizeof(cwd)))
	{
		env_set(&msh->env, "OLDPWD", oldpwd);
		env_set(&msh->env, "PWD", cwd);
	}
}

static char	*get_cd_target(t_shell *msh, char *path)
{
	if (!path || ft_strcmp(path, "~") == 0)
		return (get_env_value(msh, "HOME"));
	if (ft_strcmp(path, "-") == 0)
		return (get_env_value(msh, "OLDPWD"));
	return (path);
}

void	ft_cd(t_shell *msh, char *path)
{
	char	oldpwd[PATH_MAX];
	char	*target;

	if (!getcwd(oldpwd, sizeof(oldpwd)))
		oldpwd[0] = '\0';
	target = get_cd_target(msh, path);
	if (!target)
	{
		ft_putstr_fd("minishell: cd: HOME not set\n", 2);
		msh->exit_status = 1;
		return ;
	}
	if (chdir(target) == -1)
	{
		perror("minishell: cd");
		msh->exit_status = 1;
		return ;
	}
	update_pwd_vars(msh, oldpwd);
	msh->exit_status = 0;
}
