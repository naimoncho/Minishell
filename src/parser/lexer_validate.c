/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_validate.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncheniou <ncheniou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 13:09:37 by ncheniou          #+#    #+#             */
/*   Updated: 2025/12/15 13:09:38 by ncheniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

int	validate_lexer(t_lexer *lex)
{
	if (!lex)
		return (0);
	if (!check_pipe_position(lex))
		return (0);
	if (!check_consecutive_pipes(lex))
		return (0);
	if (!check_redirection_targets(lex))
		return (0);
	return (1);
}
