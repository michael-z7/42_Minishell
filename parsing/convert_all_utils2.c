/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   convert_all_utils2.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtrojano <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/16 19:32:11 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/04 20:52:34 by mtrojano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	get_cur_ix(char **arr)
{
	int	index;

	index = 0;
	while (arr[index])
		index++;
	if (index == 0)
		return (0);
	return (index - 1);
}

int	join_whole(t_shell *mini, char *str, int i)
{
	int	last;

	last = 0;
	if (i == 0 || mini->first_added == 0)
	{
		mini->conv_tkns = add_to_array(mini->conv_tkns, str);
		if (!mini->conv_tkns)
			return (-1);
		mini->first_added = 1;
	}
	else if (i > 0 && mini->first_added == 1)
	{
		last = get_cur_ix(mini->conv_tkns);
		mini->conv_tkns[last] = ft_strjoin_gnl(mini->conv_tkns[last],
				str, -1, 0);
		if (!mini->conv_tkns[last])
			return (-1);
	}
	return (0);
}

int	split_by_space(t_shell *mini, char *str, int i)
{
	char	**separated;
	int		pos;

	pos = 0;
	separated = ft_split(str, ' ');
	if (!separated)
		return (-1);
	if (i > 0 && separated[0] && mini->first_added == 1)
	{
		if (join_whole(mini, separated[0], i) == -1)
			return (free_env(&separated), -1);
		pos++;
	}
	while (separated[pos])
	{
		mini->conv_tkns = add_to_array(mini->conv_tkns, separated[pos]);
		if (!mini->conv_tkns)
			return (free_env(&separated), -1);
		pos++;
		mini->first_added = 1;
	}
	free_env(&separated);
	return (0);
}

int	update_valid_sign_id(t_shell *mini)
{
	int	i;

	i = 0;
	free_int(&mini->valid_sign_id);
	mini->valid_sign_id = malloc(1 * sizeof(int));
	if (!mini->valid_sign_id)
		return (-1);
	mini->valid_sign_id[0] = -1;
	while (mini->new_valid_id[i] != -1)
	{
		mini->valid_sign_id = add_id(mini->valid_sign_id,
				mini->new_valid_id[i]);
		if (!mini->valid_sign_id)
			return (-1);
		i++;
	}
	free_int(&mini->new_valid_id);
	return (0);
}

int	only_space(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] != ' ')
			return (-1);
		i++;
	}
	return (0);
}
