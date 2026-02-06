/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncheniou <ncheniou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 13:10:42 by ncheniou          #+#    #+#             */
/*   Updated: 2025/12/15 13:10:49 by ncheniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_signal = S_BASE;

static void	reset_loop(t_shell *msh, char *line)
{
	if (msh->lexer)
	{
		free_lexer(msh->lexer);
		msh->lexer = NULL;
	}
	if (msh->parser)
	{
		free_parser(msh->parser);
		msh->parser = NULL;
	}
	if (line)
		free(line);
}

static void	process_input(t_shell *msh, char *line)
{
	if (*line)
		add_history(line);
	tokenize_line(msh, line);
	if (validate_tokens(msh->lexer))
	{
		reset_loop(msh, line);
		return ;
	}
	parse_lexer(msh);
	if (msh->parser)
		executer(msh);
	reset_loop(msh, line);
}

static void	handle_sigint_main(t_shell *msh)
{
	if (g_signal == S_SIGINT)
	{
		msh->exit_status = 130;
		g_signal = S_BASE;
	}
}

int	main(int argc, char **argv, char **envp)
{
	t_shell	msh;
	char	*line;

	init_shell(&msh, argc, argv, envp);
	signal(SIGINT, sigint_handler);
	signal(SIGQUIT, SIG_IGN);
	while (1)
	{
		line = readline("minishell$ ");
		handle_sigint_main(&msh);
		if (!line)
		{
			write(1, "exit\n", 5);
			break ;
		}
		process_input(&msh, line);
	}
	decrease_shlvl(&msh);
	free_env(msh.env);
	rl_clear_history();
	return (msh.exit_status);
}
