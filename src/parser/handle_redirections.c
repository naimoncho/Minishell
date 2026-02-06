/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_redirections.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncheniou <ncheniou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 13:09:19 by ncheniou          #+#    #+#             */
/*   Updated: 2025/12/15 13:09:22 by ncheniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

/*
 * Gestiona los tokens de redirección y asigna los fds
 * correspondientes al parser actual.
 */
static t_lexer	*handle_redir_in(t_parser *token, t_lexer *lex)
{
	lex = lex->next;
	if (lex && lex->type == T_GENERAL)
		token->red_in = open(lex->data, O_RDONLY);
	return (lex);
}

static t_lexer	*handle_redir_out(t_parser *token, t_lexer *lex)
{
	lex = lex->next;
	if (lex && lex->type == T_GENERAL)
		token->red_out = open(lex->data, O_CREAT | O_WRONLY | O_TRUNC, 0644);
	return (lex);
}

static t_lexer	*handle_append(t_parser *token, t_lexer *lex)
{
	lex = lex->next;
	if (lex && lex->type == T_GENERAL)
		token->red_out = open(lex->data, O_CREAT | O_WRONLY | O_APPEND, 0644);
	return (lex);
}

static t_lexer	*handle_heredoc(t_shell *msh, t_parser *token, t_lexer *lex)
{
	lex = lex->next;
	if (lex && lex->type == T_GENERAL)
		token->red_in = handle_heredoc_pipe(msh, lex->data);
	return (lex);
}

t_lexer	*handle_redirection_token(t_shell *msh, t_parser *token,
		t_lexer *lex)
{
	if (lex->type == T_REDIR_IN)
	{
		lex = handle_redir_in(token, lex);
	}
	else if (lex->type == T_REDIR_OUT)
	{
		lex = handle_redir_out(token, lex);
	}
	else if (lex->type == T_APPEND)
	{
		lex = handle_append(token, lex);
	}
	else if (lex->type == T_HEREDOC)
	{
		lex = handle_heredoc(msh, token, lex);
	}
	if (lex && lex->type == T_GENERAL)
		lex = lex->next;
	return (lex);
}
