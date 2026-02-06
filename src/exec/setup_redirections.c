/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   setup_redirections.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncheniou <ncheniou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 13:08:57 by ncheniou          #+#    #+#             */
/*   Updated: 2025/12/15 13:08:58 by ncheniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

/*
 * Aplica redirecciones según los campos del parser.
 *
 * cmd->red_in  = fd de input (archivo o heredoc)
 * cmd->red_out = fd de output (archivo o append)
 *
 * Si hay heredoc, su fd ya es el extremo de lectura del pipe.
 */
int	setup_redirections(t_parser *cmd)
{
	if (cmd->red_in == -1 || cmd->red_out == -1)
		return (1);
	if (cmd->red_in > 0)
	{
		if (dup2(cmd->red_in, STDIN_FILENO) == -1)
		{
			perror("dup2 red_in");
			return (1);
		}
		close(cmd->red_in);
	}
	if (cmd->red_out > 0)
	{
		if (dup2(cmd->red_out, STDOUT_FILENO) == -1)
		{
			perror("dup2 red_out");
			return (1);
		}
		close(cmd->red_out);
	}
	return (0);
}
