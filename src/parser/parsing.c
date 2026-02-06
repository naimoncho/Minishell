/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncheniou <ncheniou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 13:09:48 by ncheniou          #+#    #+#             */
/*   Updated: 2025/12/15 13:09:49 by ncheniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

static void	process_general_token(t_shell *shell, t_parser *curp, t_lexer *lex)
{
	char	*expanded;

	if (lex->in_single_quotes)
		append_token_cmd(&curp->cmd, lex->data);
	else if (ft_strchr(lex->data, '$'))
	{
		expanded = expand_variables(shell, lex->data, lex->in_single_quotes);
		if (expanded)
		{
			append_token_cmd(&curp->cmd, expanded);
			free(expanded);
		}
	}
	else
		append_token_cmd(&curp->cmd, lex->data);
}

static t_parser	*init_parser(t_parser **head)
{
	t_parser	*curp;

	*head = NULL;
	curp = pnew();
	if (!curp)
		return (NULL);
	pappend(head, curp);
	return (curp);
}

static t_parser	*handle_pipe_token(t_parser **head)
{
	t_parser	*new;

	new = pnew();
	if (!new)
		return (NULL);
	pappend(head, new);
	return (new);
}

static t_lexer	*process_token_type(t_shell *shell, t_parser **curp,
		t_lexer *lex, t_parser **head)
{
	if (lex->type == T_GENERAL)
	{
		process_general_token(shell, *curp, lex);
		return (lex->next);
	}
	else if (lex->type == T_PIPE)
	{
		*curp = handle_pipe_token(head);
		if (!*curp)
			return (NULL);
		return (lex->next);
	}
	else if (lex->type == T_REDIR_IN || lex->type == T_REDIR_OUT
		|| lex->type == T_APPEND || lex->type == T_HEREDOC)
		return (handle_redirection_token(shell, *curp, lex));
	return (lex->next);
}

void	parse_lexer(t_shell *shell)
{
	t_lexer		*lex;
	t_parser	*head;
	t_parser	*curp;

	if (!shell || !shell->lexer)
		return ;
	lex = shell->lexer;
	curp = init_parser(&head);
	if (!curp)
		return ;
	while (lex)
	{
		lex = process_token_type(shell, &curp, lex, &head);
	}
	clean_empty_command(&head);
	shell->parser = head;
}
