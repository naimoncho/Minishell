/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncheniou <ncheniou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 13:10:22 by ncheniou          #+#    #+#             */
/*   Updated: 2025/12/15 13:10:23 by ncheniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	sigint_handler(int sig)
{
	(void)sig;
	g_signal = S_SIGINT;
	write(1, "\n", 1);
	rl_on_new_line();
	rl_replace_line("", 0);
	rl_redisplay();
}

void	init_env(t_shell *msh, char **envp)
{
	if (!envp || !*envp)
	{
		init_minimal_env(msh);
		return ;
	}
	while (*envp)
	{
		add_env_var(&msh->env, *envp);
		envp++;
	}
}

void	init_shell(t_shell *msh, int argc, char **argv, char **envp)
{
	(void)argv;
	if (argc > 1)
		ft_putstr_fd("minishell: argumentos no soportados\n", 2);
	msh->paths = NULL;
	msh->cmd_args = NULL;
	msh->cmd_argc = 0;
	msh->exit_status = 0;
	msh->lexer = NULL;
	msh->parser = NULL;
	msh->env = NULL;
	init_env(msh, envp);
	increase_shlvl(msh);
}

void	free_env(t_env *env)
{
	t_env	*tmp;

	while (env)
	{
		tmp = env->next;
		if (env->var_name)
			free(env->var_name);
		if (env->var_value)
			free(env->var_value);
		free(env);
		env = tmp;
	}
}

void	free_parser(t_parser *p)
{
	t_parser	*tmp;

	while (p)
	{
		tmp = p->next;
		if (p->cmd)
			free(p->cmd);
		if (p->red_in > 0)
			close(p->red_in);
		if (p->red_out > 0)
			close(p->red_out);
		free(p);
		p = tmp;
	}
}
