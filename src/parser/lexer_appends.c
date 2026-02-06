/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_appends.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncheniou <ncheniou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 13:09:30 by ncheniou          #+#    #+#             */
/*   Updated: 2025/12/15 13:09:31 by ncheniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

t_lexer	*new_lex(const char *s, int type)
{
	t_lexer	*lex;

	lex = malloc(sizeof(*lex));
	if (!lex)
		return (NULL);
	lex->index = 0;
	if (s)
		lex->data = ft_strdup(s);
	else
		lex->data = NULL;
	lex->type = type;
	lex->in_single_quotes = 0;
	lex->in_double_quotes = 0;
	lex->next = NULL;
	return (lex);
}

void	append_lex(t_lexer **head, t_lexer *new_lex)
{
	t_lexer	*temp;

	if (!head || !new_lex)
		return ;
	if (*head)
	{
		temp = *head;
		while (temp->next)
			temp = temp->next;
		temp->next = new_lex;
	}
	else
		*head = new_lex;
}

char	*word_read(const char **str)
{
	t_info	info;

	info = word_read_quotes(str);
	return (info.content);
}
