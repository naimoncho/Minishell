/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_redirect.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncheniou <ncheniou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 13:09:51 by ncheniou          #+#    #+#             */
/*   Updated: 2025/12/15 13:09:52 by ncheniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

/*
 * Comprueba errores de sintaxis comunes antes de parsear:
 * - Redirecciones sin archivo
 * - Pipe al principio o final
 * - Duplicados tipo "||" o "|>"
 */
static int	check_redir_syntax(t_lexer *lex)
{
	t_lexer	*next;

	if (lex->type == T_REDIR_IN || lex->type == T_REDIR_OUT
		|| lex->type == T_APPEND || lex->type == T_HEREDOC)
	{
		next = lex->next;
		if (!next || next->type != T_GENERAL)
		{
			ft_putendl_fd("minishell: syntax error near unexpected token", 2);
			return (1);
		}
	}
	return (0);
}

static int	check_pipe_syntax(t_lexer *lex, int expect_cmd)
{
	if (lex->type == T_PIPE)
	{
		if (expect_cmd || !lex->next || lex->next->type == T_PIPE)
		{
			ft_putendl_fd("minishell: syntax error near unexpected token `|`",
				2);
			return (1);
		}
		return (2);
	}
	return (0);
}

int	validate_tokens(t_lexer *lex)
{
	int	pipe_check;
	int	expect_cmd;

	expect_cmd = 1;
	while (lex)
	{
		if (check_redir_syntax(lex))
			return (1);
		pipe_check = check_pipe_syntax(lex, expect_cmd);
		if (pipe_check == 1)
			return (1);
		if (pipe_check == 2)
			expect_cmd = 1;
		else
			expect_cmd = 0;
		lex = lex->next;
	}
	return (0);
}
