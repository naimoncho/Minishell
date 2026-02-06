/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child_process.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncheniou <ncheniou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 13:08:23 by ncheniou          #+#    #+#             */
/*   Updated: 2025/12/15 13:08:25 by ncheniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

static void	redirect_input(int fd_in)
{
	if (fd_in != STDIN_FILENO)
	{
		if (dup2(fd_in, STDIN_FILENO) == -1)
		{
			perror("dup2 stdin");
			exit(1);
		}
		close(fd_in);
	}
}

static void	redirect_output(int pipefd[2], int has_next)
{
	if (has_next)
	{
		close(pipefd[0]);
		if (dup2(pipefd[1], STDOUT_FILENO) == -1)
		{
			perror("dup2 stdout");
			exit(1);
		}
		close(pipefd[1]);
	}
}

void	child_routine(t_shell *msh, t_parser *node, int fd_in, int pipefd[2])
{
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	redirect_input(fd_in);
	redirect_output(pipefd, (node->next != NULL));
	if (setup_redirections(node))
		exit(1);
	exec_cmd(msh, msh->cmd_args);
	exit(0);
}
