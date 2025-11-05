/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quotes_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtrojano <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/07 19:58:19 by mtrojano          #+#    #+#             */
/*   Updated: 2024/03/07 20:02:11 by mtrojano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	move_to_the_end_of_quote(char *str, int pos)
{
	int		moves;
	char	quote;

	moves = 1;
	quote = str[pos];
	pos++;
	while (str[pos] != quote)
	{
		moves++;
		pos++;
	}
	return (moves);
}

int	len_to_cut(int *index)
{
	int	len;

	len = 0;
	while (index[len] != -1)
		len++;
	return (len);
}

int	has_quotes(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '\'' || str[i] == '"')
			return (0);
		i++;
	}
	return (-1);
}
