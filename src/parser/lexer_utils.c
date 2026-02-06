/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncheniou <ncheniou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 13:09:33 by ncheniou          #+#    #+#             */
/*   Updated: 2025/12/15 13:09:34 by ncheniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

int	check_pipe_position(t_lexer *lex)
{
	t_lexer	*last;

	if (lex && lex->type == T_PIPE)
	{
		ft_putstr_fd("minishell: syntax error near "
			"unexpected token `|'\n", 2);
		return (0);
	}
	last = lex;
	while (last && last->next)
		last = last->next;
	if (last && last->type == T_PIPE)
	{
		ft_putstr_fd("minishell: syntax error near "
			"unexpected token `|'\n", 2);
		return (0);
	}
	return (1);
}

int	check_consecutive_pipes(t_lexer *lex)
{
	while (lex)
	{
		if (lex->type == T_PIPE && lex->next && lex->next->type == T_PIPE)
		{
			ft_putstr_fd("minishell: syntax error near "
				"unexpected token `|'\n",
				2);
			return (0);
		}
		lex = lex->next;
	}
	return (1);
}

int	check_redirection_targets(t_lexer *lex)
{
	while (lex)
	{
		if (lex->type == T_APPEND || lex->type == T_REDIR_IN
			|| lex->type == T_REDIR_OUT || lex->type == T_HEREDOC)
		{
			if (!lex->next || lex->next->type != T_GENERAL)
			{
				if (lex->type == T_REDIR_IN)
					ft_putstr_fd("minishell: syntax error near "
						"unexpected token `<'\n", 2);
				else if (lex->type == T_REDIR_OUT)
					ft_putstr_fd("minishell: syntax error near "
						"unexpected token `>'\n", 2);
				else if (lex->type == T_APPEND)
					ft_putstr_fd("minishell: syntax error near "
						"unexpected token `>>'\n", 2);
				else if (lex->type == T_HEREDOC)
					ft_putstr_fd("minishell: syntax error near "
						"unexpected token `<<'\n", 2);
				return (0);
			}
		}
		lex = lex->next;
	}
	return (1);
}

static t_lexer	*skip_redirections(t_lexer *lex)
{
	while (lex && (lex->type == T_REDIR_IN || lex->type == T_REDIR_OUT
			|| lex->type == T_APPEND || lex->type == T_HEREDOC))
	{
		lex = lex->next;
		if (lex && lex->type == T_GENERAL)
			lex = lex->next;
	}
	return (lex);
}

int	check_empty_commands(t_lexer *lex)
{
	t_lexer	*prev;
	t_lexer	*next;

	prev = NULL;
	while (lex)
	{
		if (lex->type == T_PIPE && prev && prev->type == T_PIPE)
		{
			return (ft_putstr_fd("minishell: syntax error near "
					"unexpected token `|'\n", 2), 0);
		}
		if (lex->type == T_PIPE)
		{
			next = skip_redirections(lex->next);
			if (!next || next->type == T_PIPE)
			{
				return (ft_putstr_fd("minishell: syntax error near "
						"unexpected token `|'\n", 2), 0);
			}
		}
		prev = lex;
		lex = lex->next;
	}
	return (1);
}
