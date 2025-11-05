/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quotes_format.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtrojano <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/24 23:36:12 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/03 17:44:07 by mtrojano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	*find_closed(char *str)
{
	int	*index;
	int	i;
	int	pos;

	i = 0;
	pos = 0;
	index = malloc((ft_strlen(str) + 1) * sizeof(int));
	if (!index)
		return (NULL);
	while (str[pos])
	{
		if (unclosed_q(str, pos) == -1)
		{
			index[i] = pos;
			pos += move_to_the_end_of_quote(str, pos);
			index[i + 1] = pos;
			i += 2;
		}
		pos++;
	}
	index[i] = -1;
	return (index);
}

int	is_closed_quote(int pos, int *index)
{
	int	i;

	i = 0;
	while (index[i] != -1)
	{
		if (pos == index[i])
			return (0);
		i++;
	}
	return (-1);
}

char	*get_rid_of_quotes(char *token)
{
	int		pos;
	int		f_pos;
	int		len;
	int		*index;
	char	*final_token;

	pos = 0;
	f_pos = 0;
	index = find_closed(token);
	if (!index)
		return (NULL);
	len = ft_strlen(token) - len_to_cut(index);
	final_token = malloc(len + 1);
	if (!final_token)
		return (free(index), NULL);
	while (token[pos])
	{
		if (is_closed_quote(pos, index) == 0)
			pos++;
		else
			final_token[f_pos++] = token[pos++];
	}
	final_token[f_pos] = '\0';
	free(token);
	return (free(index), final_token);
}
