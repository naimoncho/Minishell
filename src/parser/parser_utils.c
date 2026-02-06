/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncheniou <ncheniou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 13:09:43 by ncheniou          #+#    #+#             */
/*   Updated: 2025/12/15 13:09:45 by ncheniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

/*
 * Comprueba y elimina el primer nodo del parser si está vacío.
 */
void	clean_empty_command(t_parser **token)
{
	t_parser	*temp;

	if (*token && (*token)->cmd == NULL && (*token)->red_in <= 0
		&& (*token)->red_out <= 0)
	{
		temp = *token;
		*token = (*token)->next;
		free(temp->cmd);
		free(temp);
	}
}

t_parser	*pnew(void)
{
	t_parser	*p;

	p = malloc(sizeof(*p));
	if (!p)
		return (NULL);
	p->cmd = NULL;
	p->red_in = 0;
	p->red_out = 0;
	p->next = NULL;
	return (p);
}

void	pappend(t_parser **head, t_parser *newp)
{
	t_parser	*temp;

	if (!head || !newp)
		return ;
	if (*head)
	{
		temp = *head;
		while (temp->next)
			temp = temp->next;
		temp->next = newp;
	}
	else
		*head = newp;
}

void	append_token_cmd(char **dst, const char *token)
{
	size_t	len1;
	size_t	len2;
	char	*new;

	if (!token)
		return ;
	if (!*dst)
	{
		*dst = ft_strdup(token);
		return ;
	}
	len1 = ft_strlen(*dst);
	len2 = ft_strlen(token);
	new = malloc(len1 + len2 + 2);
	ft_memcpy(new, *dst, len1);
	new[len1] = ' ';
	ft_memcpy(new + len1 + 1, token, len2);
	new[len1 + len2 + 1] = '\0';
	free(*dst);
	*dst = new;
}
