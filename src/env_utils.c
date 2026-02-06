/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncheniou <ncheniou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 13:10:15 by ncheniou          #+#    #+#             */
/*   Updated: 2025/12/15 13:10:16 by ncheniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_env	*env_find(t_env *env, char *key)
{
	int	len;

	if (!key)
		return (NULL);
	len = ft_strlen(key);
	while (env)
	{
		if (ft_strncmp(env->var_name, key, len) == 0
			&& env->var_name[len] == '\0')
			return (env);
		env = env->next;
	}
	return (NULL);
}

static void	append_new_env(t_env **env, char *key, char *value)
{
	char	*tmp;
	char	*entry;
	char	*val_ptr;

	val_ptr = value;
	if (!val_ptr)
		val_ptr = "";
	tmp = ft_strjoin(key, "=");
	if (!tmp)
		return ;
	entry = ft_strjoin(tmp, val_ptr);
	free(tmp);
	if (!entry)
		return ;
	add_env_var(env, entry);
	free(entry);
}

void	env_set(t_env **env, char *key, char *value)
{
	t_env	*node;

	if (!key || !env)
		return ;
	node = env_find(*env, key);
	if (node)
	{
		free(node->var_value);
		if (value)
			node->var_value = ft_strdup(value);
		else
			node->var_value = NULL;
	}
	else
		append_new_env(env, key, value);
}
