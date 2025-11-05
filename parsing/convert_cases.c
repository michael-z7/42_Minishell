/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   convert_cases.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mehmeyil <mehmeyil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/20 18:57:52 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/16 17:14:42 by mehmeyil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	was_expanded(t_shell *mini, int i)
{
	int	x;
	int	y;

	y = 0;
	while (y < i)
	{
		x = 0;
		while (mini->expanded[x] != -1)
		{
			if (mini->expanded[x] == y)
				return (0);
			x++;
		}
		y++;
	}
	return (-1);
}

int	export_check(t_shell *mini, int i)
{
	if (mini->export == 1 && i > 0)
	{
		if (was_expanded(mini, i) == -1
			&& ft_strchr(mini->temp[i -1], '=') != 0)
			return (0);
	}
	return (-1);
}

int	no_quotes(t_shell *mini, int i)
{
	if (between_quotes(mini->temp[i]) == -1
		&& has_dollar(mini->temp[i]) == 0)
	{
		if (export_check(mini, i) == 0)
		{
			if (extract_convert_and_add(mini, i) == -1)
				return (-1);
			mini->expanded = add_id(mini->expanded, i);
			if (!mini->expanded)
				return (-1);
		}
		else if (convert_split_add(mini, mini->temp[i], i) == -1)
			return (-1);
		mini->expanded = add_id(mini->expanded, i);
		if (!mini->expanded)
			return (-1);
	}
	return (0);
}

int	double_quotes(t_shell *mini, int i)
{
	if (between_quotes(mini->temp[i]) == 2
		&& has_dollar(mini->temp[i]) == 0)
	{
		if (extract_convert_and_add(mini, i) == -1)
			return (-1);
		mini->expanded = add_id(mini->expanded, i);
		if (!mini->expanded)
			return (-1);
	}
	return (0);
}

int	case_three(t_shell *mini, int i)
{
	mini->temp[i] = get_rid_of_quotes(mini->temp[i]);
	if (!mini->temp[i])
		return (-1);
	if (join_whole(mini, mini->temp[i], i) == -1)
		return (-1);
	return (0);
}
