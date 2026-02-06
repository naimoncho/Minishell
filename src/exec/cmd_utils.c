/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncheniou <ncheniou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 13:08:38 by ncheniou          #+#    #+#             */
/*   Updated: 2025/12/15 13:08:39 by ncheniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

int	is_builtin(char *cmd)
{
	if (ft_strcmp(cmd, "cd") == 0)
		return (1);
	if (ft_strcmp(cmd, "echo") == 0)
		return (1);
	if (ft_strcmp(cmd, "env") == 0)
		return (1);
	if (ft_strcmp(cmd, "exit") == 0)
		return (1);
	if (ft_strcmp(cmd, "export") == 0)
		return (1);
	if (ft_strcmp(cmd, "pwd") == 0)
		return (1);
	if (ft_strcmp(cmd, "unset") == 0)
		return (1);
	return (0);
}

static int	count_env_vars(t_env *env)
{
	int	len;

	len = 0;
	while (env)
	{
		len++;
		env = env->next;
	}
	return (len);
}

static void	fill_env_array(t_env *env, char **ret)
{
	int		len;
	char	*tmp_str;

	len = 0;
	while (env)
	{
		tmp_str = ft_strjoin(env->var_name, "=");
		ret[len] = ft_strjoin(tmp_str, env->var_value);
		ft_memfree(tmp_str);
		env = env->next;
		len++;
	}
	ret[len] = NULL;
}

char	**env_to_array(t_shell *msh)
{
	int		len;
	char	**ret;

	len = count_env_vars(msh->env);
	ret = malloc(sizeof(char *) * (len + 1));
	if (!ret)
		return (NULL);
	fill_env_array(msh->env, ret);
	return (ret);
}
