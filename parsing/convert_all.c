/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   convert_all.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mehmeyil <mehmeyil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/19 19:06:30 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/16 17:23:02 by mehmeyil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	init_expanded(t_shell *mini)
{
	mini->expanded = malloc(1 * sizeof(int));
	if (!mini->expanded)
		return (throw_error(mini, MALLOC));
	mini->expanded[0] = -1;
	return (0);
}

int	extract_convert_and_add(t_shell *mini, int i)
{
	mini->temp[i] = get_rid_of_quotes(mini->temp[i]);
	if (!mini->temp[i])
		return (-1);
	if (extract_from_cdq(mini, i) == -1)
		return (free_str(&mini->new_temp_str), -1);
	if (mini->new_temp_str[0] == '\0')
		return (free_str(&mini->new_temp_str), 0);
	else if (join_whole(mini, mini->new_temp_str, i) == -1)
		return (free_str(&mini->new_temp_str), -1);
	free_str(&mini->new_temp_str);
	return (0);
}

int	convert(t_shell *mini, int i, int x)
{
	if (init_expanded(mini) == -1)
		return (-1);
	while (mini->temp[i])
	{
		x = check_case(mini, i);
		if (x == 1)
		{
			if (no_quotes(mini, i) == -1)
				return (-1);
		}
		else if (x == 2)
		{
			if (double_quotes(mini, i) == -1)
				return (-1);
		}
		else if (x == 3)
		{
			if (case_three(mini, i) == -1)
				return (-1);
		}
		i++;
	}
	free_int(&mini->expanded);
	return (0);
}

int	prep_and_conv_all(t_shell *mini, int i)
{
	mini->export = 0;
	while (mini->tokens[i])
	{
		mini->first_added = 0;
		if (has_dollar(mini->tokens[i]) == 0)
		{
			if (init_mini_temp(mini) == -1)
				return (-1);
			if (prepare_for_var_convert_and_sep(mini, i) == -1)
				return (free_env(&mini->temp), -1);
			if (convert(mini, 0, 0) == -1)
				return (free_env(&mini->temp), free_env(&mini->tokens),
					throw_error(mini, MALLOC));
			free_env(&mini->temp);
		}
		else if (do_else(mini, i) == -1)
			return (-1);
		i++;
		if (ft_strcmp(mini->conv_tkns[get_cur_ix(mini->conv_tkns)],
				"export") == 0)
			mini->export = 1;
	}
	return (0);
}

int	convert_all(t_shell *mini)
{
	int	i;

	i = 0;
	if (mini->tokens[0] == NULL)
		return (0);
	if (prep_and_conv_all(mini, 0) == -1)
		return (-1);
	free_env(&mini->tokens);
	mini->tokens = malloc(1 * sizeof(char *));
	if (!mini->tokens)
		return (throw_error(mini, MALLOC));
	mini->tokens[0] = NULL;
	while (mini->conv_tkns[i])
	{
		mini->tokens = add_to_array(mini->tokens, mini->conv_tkns[i]);
		if (!mini->tokens)
			return (throw_error(mini, MALLOC));
		i++;
	}
	if (update_valid_sign_id(mini) == -1)
		return (throw_error(mini, MALLOC));
	return (free_env(&mini->conv_tkns), 0);
}
