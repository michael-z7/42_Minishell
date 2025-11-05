/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   convert_all_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mehmeyil <mehmeyil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/19 19:55:58 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/16 17:22:37 by mehmeyil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	check_case(t_shell *mini, int i)
{
	if (between_quotes(mini->temp[i]) == -1
		&& has_dollar(mini->temp[i]) == 0)
		return (1);
	else if (between_quotes(mini->temp[i]) == 2
		&& has_dollar(mini->temp[i]) == 0)
		return (2);
	else if (has_dollar(mini->temp[i]) == -1
		|| (has_dollar(mini->temp[i]) == 0
			&& between_quotes(mini->temp[i]) == 1))
		return (3);
	return (0);
}

int	init_mini_temp(t_shell *mini)
{
	if (!mini->temp)
	{
		mini->temp = malloc(1 * sizeof(char *));
		if (!mini->temp)
			return (throw_error(mini, MALLOC));
		mini->temp[0] = NULL;
	}
	return (0);
}

int	do_else(t_shell *mini, int i)
{
	int	new_id;

	new_id = 0;
	mini->tokens[i] = get_rid_of_quotes(mini->tokens[i]);
	if (!mini->tokens[i])
		return (throw_error(mini, MALLOC));
	mini->conv_tkns = add_to_array(mini->conv_tkns, mini->tokens[i]);
	if (!mini->conv_tkns)
		return (throw_error(mini, MALLOC));
	if (check_if_valid(mini, i) == YES)
	{
		new_id = get_cur_ix(mini->conv_tkns);
		mini->new_valid_id = add_id(mini->new_valid_id, new_id);
		if (!mini->new_valid_id)
			return (throw_error(mini, MALLOC));
	}
	return (0);
}

int	convert_split_add(t_shell *mini, char *str, int i)
{
	mini->new_temp_str = join_value(mini, str, mini->new_temp_str);
	if (!mini->new_temp_str)
		return (-1);
	if (only_space(mini->new_temp_str) == 0 || mini->new_temp_str[0] == '\0')
		return (free_str(&mini->new_temp_str), 0);
	else if (ft_strchr(mini->new_temp_str, ' ') == 0)
	{
		if (join_whole(mini, mini->new_temp_str, i) == -1)
			return (free_str(&mini->new_temp_str), -1);
	}
	else if (split_by_space(mini, mini->new_temp_str, i) == -1)
		return (free_str(&mini->new_temp_str), -1);
	free_str(&mini->new_temp_str);
	return (0);
}
