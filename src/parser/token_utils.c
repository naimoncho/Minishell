/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncheniou <ncheniou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 13:09:54 by ncheniou          #+#    #+#             */
/*   Updated: 2025/12/15 13:09:55 by ncheniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

/* Libera la lista de tokens */
void	free_lexer(t_lexer *line)
{
	t_lexer	*temp;

	while (line)
	{
		temp = line->next;
		free(line->data);
		free(line);
		line = temp;
	}
}

// void	print_tokens(t_lexer *lexer)
// {
// 	const char	*type_names[] = {"T_GENERAL", "T_PIPE", "T_REDIR_IN",
// 			"T_REDIR_OUT", "T_APPEND", "T_HEREDOC"};
// 	int			type;

// 	while (lexer)
// 	{
// 		type = lexer->type;
// 		if (type < 0 || type > 5)
// 			type = 0;
// 		printf("TOKEN: %-10s | DATA: (%s)\n", type_names[type],
// 			lexer->data ? lexer->data : "(null)");
// 		lexer = lexer->next;
// 	}
// }