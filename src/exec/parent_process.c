/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parent_process.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncheniou <ncheniou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 13:08:52 by ncheniou          #+#    #+#             */
/*   Updated: 2025/12/15 13:08:53 by ncheniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

int	parent_routine(t_shell *msh, t_parser *node, int fd_in, int pipefd[2])
{
	if (fd_in != STDIN_FILENO)
		close(fd_in);
	if (node->next)
	{
		close(pipefd[1]);
		fd_in = pipefd[0];
	}
	ft_memfree_all(msh->cmd_args);
	return (fd_in);
}
