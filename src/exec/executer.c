/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executer.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncheniou <ncheniou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 13:08:49 by ncheniou          #+#    #+#             */
/*   Updated: 2025/12/15 13:08:50 by ncheniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

static void	handle_child_status(t_shell *msh, int status)
{
	int	sig;

	if (WIFSIGNALED(status))
	{
		sig = WTERMSIG(status);
		if (sig == SIGINT)
		{
			g_signal = S_SIGINT_CMD;
			msh->exit_status = 130;
			write(1, "\n", 1);
		}
		else if (sig == SIGQUIT)
		{
			g_signal = S_SIGINT_CMD;
			msh->exit_status = 131;
			ft_putstr_fd("Quit (core dumped)\n", 2);
		}
	}
	else if (WIFEXITED(status))
		msh->exit_status = WEXITSTATUS(status);
	else
		msh->exit_status = 1;
}

static void	wait_children(t_shell *msh)
{
	int	status;

	while (wait(&status) > 0)
		handle_child_status(msh, status);
	g_signal = S_BASE;
}

static void	exec_single_builtin_helper(t_shell *msh, t_parser *node)
{
	int	saved[2];

	saved[0] = dup(STDIN_FILENO);
	saved[1] = dup(STDOUT_FILENO);
	if (setup_redirections(node) == 0)
		exec_builtin(msh, msh->cmd_args);
	dup2(saved[0], STDIN_FILENO);
	dup2(saved[1], STDOUT_FILENO);
	close(saved[0]);
	close(saved[1]);
	ft_memfree_all(msh->cmd_args);
}

static int	prepare_cmd(t_shell *msh, t_parser **node)
{
	if (!(*node)->cmd || !(*node)->cmd[0])
	{
		if ((*node)->red_in > 0)
			close((*node)->red_in);
		if ((*node)->red_out > 0)
			close((*node)->red_out);
		*node = (*node)->next;
		return (1);
	}
	msh->cmd_args = split_comands(msh, (*node)->cmd, ' ');
	if (!msh->cmd_args || !msh->cmd_args[0])
	{
		ft_memfree_all(msh->cmd_args);
		*node = (*node)->next;
		return (1);
	}
	return (0);
}

void	executer(t_shell *msh)
{
	int			fd_in;
	t_parser	*node;

	fd_in = STDIN_FILENO;
	node = msh->parser;
	while (node)
	{
		if (g_signal == SIGINT || g_signal == S_CANCEL_EXEC
			|| prepare_cmd(msh, &node))
			continue ;
		if (!node->next && is_builtin(msh->cmd_args[0]))
		{
			exec_single_builtin_helper(msh, node);
			break ;
		}
		handle_execution(msh, node, &fd_in);
		node = node->next;
	}
	wait_children(msh);
}
