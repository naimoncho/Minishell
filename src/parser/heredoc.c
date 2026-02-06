/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncheniou <ncheniou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 13:09:24 by ncheniou          #+#    #+#             */
/*   Updated: 2025/12/15 13:09:25 by ncheniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

/*
 * Crea un pipe para el heredoc, escribe las líneas introducidas
 * por el usuario hasta el delimitador y devuelve el fd de lectura.
 */

static char	*get_heredoc_delimiter(t_shell *msh, const char *limiter,
		int *expand)
{
	char	*expand_limiter;

	expand_limiter = expand_variables(msh, limiter, 0);
	*expand = (ft_strchr(limiter, '\'') == NULL && ft_strchr(limiter,
				'\"') == NULL);
	return (expand_limiter);
}

static int	check_heredoc_delimiter(char *line, const char *expand_limiter,
		const char *limiter)
{
	if (!line)
	{
		ft_putendl_fd("minishell: warning: here-document delimited by EOF",
			2);
		return (1);
	}
	if (ft_strcmp(line, expand_limiter) == 0 || ft_strcmp(line, limiter) == 0)
	{
		free(line);
		return (1);
	}
	return (0);
}

static void	write_heredoc_line(int fd, t_shell *msh, char *line, int expand)
{
	char	*expanded_line;

	if (expand)
	{
		expanded_line = expand_variables(msh, line, 0);
		write(fd, expanded_line, ft_strlen(expanded_line));
		free(expanded_line);
	}
	else
		write(fd, line, ft_strlen(line));
	write(fd, "\n", 1);
}

int	handle_heredoc_pipe(t_shell *msh, const char *limiter)
{
	int		pipefd[2];
	char	*line;
	char	*expanded_limiter;
	int		expand_content;

	expanded_limiter = get_heredoc_delimiter(msh, limiter, &expand_content);
	if (pipe(pipefd) == -1)
	{
		free(expanded_limiter);
		perror("pipe");
		return (-1);
	}
	while (1)
	{
		line = readline("> ");
		if (check_heredoc_delimiter(line, expanded_limiter, limiter))
			break ;
		write_heredoc_line(pipefd[1], msh, line, expand_content);
		free(line);
	}
	close(pipefd[1]);
	free(expanded_limiter);
	return (pipefd[0]);
}
