/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_comands_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncheniou <ncheniou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 13:10:07 by ncheniou          #+#    #+#             */
/*   Updated: 2025/12/15 13:10:08 by ncheniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

static void	skip_word(char *str, int *i)
{
	int	in_quote;

	in_quote = 0;
	while (str[*i] && (in_quote || str[*i] != ' '))
	{
		if (str[*i] == '\'' || str[*i] == '\"')
		{
			if (!in_quote)
				in_quote = str[*i];
			else if (in_quote == str[*i])
				in_quote = 0;
		}
		(*i)++;
	}
}

int	count_words(char *str, char delim)
{
	int	count;
	int	i;

	if (!str)
		return (0);
	count = 0;
	i = 0;
	while (str[i])
	{
		while (str[i] == delim)
			i++;
		if (!str[i])
			break ;
		count++;
		skip_word(str, &i);
	}
	return (count);
}

static int	copy_quoted_content(char *word, char *result, int *i, int *j)
{
	char	quote;

	quote = word[*i];
	(*i)++;
	while (word[*i] && word[*i] != quote)
		result[(*j)++] = word[(*i)++];
	if (word[*i] == quote)
		(*i)++;
	return (1);
}

char	*remove_outer_quotes(char *word)
{
	char	*result;
	int		i;
	int		j;

	result = malloc(ft_strlen(word) + 1);
	if (!result)
		return (NULL);
	i = 0;
	j = 0;
	while (word[i])
	{
		if (word[i] == '\'' || word[i] == '\"')
			copy_quoted_content(word, result, &i, &j);
		else
			result[j++] = word[i++];
	}
	result[j] = '\0';
	free(word);
	return (result);
}
