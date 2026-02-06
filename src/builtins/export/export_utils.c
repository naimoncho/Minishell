/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncheniou <ncheniou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 12:58:28 by ncheniou          #+#    #+#             */
/*   Updated: 2025/12/15 14:36:30 by ncheniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_valid_identifier(char *s)
{
	int	i;

	i = 0;
	if (!s || (!ft_isalpha(s[0]) && s[0] != '_'))
		return (0);
	while (s[i])
	{
		if (!ft_isalnum(s[i]) && s[i] != '_')
			return (0);
		i++;
	}
	return (1);
}

static void	sort_env_array(t_env **arr, int size)
{
	int		i;
	int		j;
	t_env	*tmp;

	i = 0;
	while (i < size - 1)
	{
		j = i + 1;
		while (j < size)
		{
			if (ft_strcmp(arr[i]->var_name, arr[j]->var_name) > 0)
			{
				tmp = arr[i];
				arr[i] = arr[j];
				arr[j] = tmp;
			}
			j++;
		}
		i++;
	}
}

void	print_sorted_env(t_env *env)
{
	t_env	**arr;
	t_env	*tmp;
	int		size;
	int		i;

	size = 0;
	tmp = env;
	while (tmp && ++size)
		tmp = tmp->next;
	arr = malloc(sizeof(t_env *) * size);
	if (!arr)
		return ;
	tmp = env;
	i = 0;
	while (tmp)
	{
		arr[i++] = tmp;
		tmp = tmp->next;
	}
	sort_env_array(arr, size);
	i = -1;
	while (++i < size)
		print_export_line(arr[i]);
	free(arr);
}

void	print_export_line(t_env *node)
{
	ft_putstr_fd("declare -x ", 1);
	ft_putstr_fd(node->var_name, 1);
	if (node->var_value)
	{
		ft_putstr_fd("=\"", 1);
		ft_putstr_fd(node->var_value, 1);
		ft_putstr_fd("\"", 1);
	}
	ft_putstr_fd("\n", 1);
}

void	export_set_var(t_env **env, char *arg)
{
	char	*key;
	char	*val;
	t_env	*node;

	get_export_key_value(arg, &key, &val);
	if (!is_valid_identifier(key))
		return (print_export_error(arg, key, val));
	node = env_find(*env, key);
	if (node)
	{
		free(node->var_value);
		node->var_value = val;
		free(key);
	}
	else
	{
		env_set(env, key, val);
		free(key);
		free(val);
	}
}
