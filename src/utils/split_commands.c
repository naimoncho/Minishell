/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_commands.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncheniou <ncheniou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 13:10:12 by ncheniou          #+#    #+#             */
/*   Updated: 2025/12/15 13:10:13 by ncheniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

static char	*extract_word(char *str, int *index, char delim)
{
	int		start;
	int		in_quote;
	char	*word;

	start = *index;
	in_quote = 0;
	while (str[*index] && (in_quote || str[*index] != delim))
	{
		if (str[*index] == '\'' || str[*index] == '\"')
		{
			if (!in_quote)
				in_quote = str[*index];
			else if (in_quote == str[*index])
				in_quote = 0;
		}
		(*index)++;
	}
	word = ft_substr(str, start, *index - start);
	return (remove_outer_quotes(word));
}

char	**split_comands(t_shell *msh, char *str, char delim)
{
	char	**result;
	int		word_count;
	int		i;
	int		j;

	word_count = count_words(str, delim);
	result = ft_calloc(sizeof(char *), word_count + 1);
	i = 0;
	j = 0;
	while (str[i] && j < word_count)
	{
		while (str[i] == delim)
			i++;
		if (!str[i])
			break ;
		result[j] = extract_word(str, &i, delim);
		j++;
	}
	msh->cmd_argc = j;
	return (result);
}
