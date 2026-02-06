/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncheniou <ncheniou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 13:10:18 by ncheniou          #+#    #+#             */
/*   Updated: 2025/12/15 13:10:20 by ncheniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static t_env	*create_env_node(const char *var)
{
	t_env	*new;
	char	*equal;

	new = malloc(sizeof(t_env));
	if (!new)
		return (NULL);
	equal = ft_strchr(var, '=');
	if (equal)
	{
		new->var_name = ft_substr(var, 0, equal - var);
		new->var_value = ft_strdup(equal + 1);
	}
	else
	{
		new->var_name = ft_strdup(var);
		new->var_value = NULL;
	}
	new->next = NULL;
	return (new);
}

void	add_env_var(t_env **env, const char *var)
{
	t_env	*new;
	t_env	*tmp;

	if (!var)
		return ;
	new = create_env_node(var);
	if (!new)
		return ;
	if (!*env)
		*env = new;
	else
	{
		tmp = *env;
		while (tmp->next)
			tmp = tmp->next;
		tmp->next = new;
	}
}

void	add_env_pair(t_env **env, const char *key, const char *value)
{
	char	*tmp;
	char	*entry;

	tmp = ft_strjoin(key, "=");
	if (!tmp)
		return ;
	if (value)
		entry = ft_strjoin(tmp, value);
	else
		entry = ft_strjoin(tmp, "");
	free(tmp);
	if (!entry)
		return ;
	add_env_var(env, entry);
	free(entry);
}

void	init_minimal_env(t_shell *msh)
{
	char	cwd[PATH_MAX];

	if (getcwd(cwd, sizeof(cwd)))
		add_env_pair(&msh->env, "PWD", cwd);
	else
		add_env_pair(&msh->env, "PWD", "/");
	add_env_pair(&msh->env, "SHLVL", "1");
	add_env_pair(&msh->env, "PATH", "/usr/bin:/bin:/usr/sbin:/sbin");
}
