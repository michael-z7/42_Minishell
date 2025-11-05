/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_sign.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtrojano <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/26 16:17:32 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/12 17:52:52 by mtrojano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	*add_id(int *arr, int id)
{
	int	*temp;
	int	size;

	size = 0;
	if (id < 0)
		return (arr);
	while (arr[size] != -1)
		size++;
	temp = malloc((size + 2) * sizeof(int));
	if (!temp)
		return (NULL);
	size = 0;
	while (arr[size] != -1)
	{
		temp[size] = arr[size];
		size++;
	}
	temp[size] = id;
	temp[size + 1] = -1;
	free_int(&arr);
	return (temp);
}

int	contains_sign(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if ((str[i] == '|' || str[i] == '<' || str[i] == '>')
			&& is_sign(str, i) == 0)
			return (0);
		i++;
	}
	return (-1);
}

int	check_if_valid(t_shell *mini, int index)
{
	int	i;

	i = 0;
	while (mini->valid_sign_id[i] != -1)
	{
		if (index == mini->valid_sign_id[i])
			return (YES);
		i++;
	}
	return (NO);
}

int	validate_sign(t_shell *mini)
{
	int	i;

	i = 0;
	while (mini->tokens[i])
	{
		if (has_quotes(mini->tokens[i]) == -1)
		{
			if (contains_sign(mini->tokens[i]) == 0)
			{
				mini->valid_sign_id = add_id(mini->valid_sign_id, i);
				if (!mini->valid_sign_id)
					return (throw_error(mini, MALLOC));
			}
		}
		i++;
	}
	return (0);
}
