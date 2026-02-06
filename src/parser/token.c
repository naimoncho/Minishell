/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncheniou <ncheniou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 13:09:58 by ncheniou          #+#    #+#             */
/*   Updated: 2025/12/15 13:09:59 by ncheniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

//void		print_tokens(t_lexer *lexer);
/* Maneja redirecciones y tuberías */
static int	handle_double_char_redir(char c, const char *next, t_lexer **head)
{
	if (c == '>' && *next == '>')
	{
		append_lex(head, new_lex(NULL, T_APPEND));
		return (2);
	}
	if (c == '<' && *next == '<')
	{
		append_lex(head, new_lex(NULL, T_HEREDOC));
		return (2);
	}
	return (0);
}

static int	handle_redirections(const char **str, t_lexer **head)
{
	int	result;

	if (!str || !*str || !**str)
		return (0);
	if (**str == '|')
	{
		append_lex(head, new_lex(NULL, T_PIPE));
		return (1);
	}
	result = handle_double_char_redir(**str, *str + 1, head);
	if (result > 0)
		return (result);
	if (**str == '>')
	{
		append_lex(head, new_lex(NULL, T_REDIR_OUT));
		return (1);
	}
	if (**str == '<')
	{
		append_lex(head, new_lex(NULL, T_REDIR_IN));
		return (1);
	}
	return (0);
}

/* Tokeniza una línea y genera la lista de t_lexer */
static int	process_word_token(const char **ptr, t_lexer **head)
{
	t_info	word_info;
	t_lexer	*new_token;

	word_info = word_read_quotes(ptr);
	if (!word_info.content)
	{
		return (0);
	}
	if (word_info.content && *word_info.content != '\0')
	{
		new_token = new_lex(word_info.content, T_GENERAL);
		new_token->in_single_quotes = (word_info.quote_type == 1);
		new_token->in_double_quotes = (word_info.quote_type == 2);
		append_lex(head, new_token);
	}
	free(word_info.content);
	return (1);
}

static void	tokenize_loop(const char **ptr, t_lexer **head)
{
	int	adv;

	while (**ptr)
	{
		if (isspace((unsigned char)**ptr))
		{
			(*ptr)++;
			continue ;
		}
		adv = handle_redirections(ptr, head);
		if (adv > 0)
		{
			(*ptr) += adv;
			continue ;
		}
		if (!process_word_token(ptr, head))
		{
			free_lexer(*head);
			*head = NULL;
			return ;
		}
	}
}

void	tokenize_line(t_shell *shell, const char *s)
{
	t_lexer		*head;
	const char	*ptr;

	if (!shell || !s)
		return ;
	head = NULL;
	ptr = s;
	tokenize_loop(&ptr, &head);
	if (!head)
	{
		shell->lexer = NULL;
		return ;
	}
	if (!validate_lexer(head))
	{
		free_lexer(head);
		shell->lexer = NULL;
		return ;
	}
	shell->lexer = head;
}
// #ifdef DEBUG_TOKENS
// print_tokens(shell->lexer);
// #endif