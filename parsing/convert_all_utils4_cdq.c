/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   convert_all_utils4_cdq.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mehmeyil <mehmeyil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/19 22:14:14 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/16 17:03:46 by mehmeyil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	extract_dollar_cdq(char *str, int start, int end, t_shell *mini)
{
	char	*part;

	if (str[end] && str[end] == '$' && (ft_isalnum(str[end + 1]) == 1
			|| str[end + 1] == '_'))
	{
		end++;
		while (str[end] && str[end] != '$'
			&& str[end] != '"' && str[end] != '\''
			&& (ft_isalnum(str[end]) == 1 || str[end] == '_'))
			end++;
		part = ft_substr(str, start, (size_t)(end - start));
		if (!part)
			return (-1);
		mini->temp_cdq = add_to_array(mini->temp_cdq, part);
		if (!mini->temp_cdq)
			return (free(part), -1);
		free(part);
		return (end);
	}
	return (end);
}

int	extract_rest2_cdq(char *str, int start, int end, t_shell *mini)
{
	char	*part;

	if (str[end] && (str[end] != '$'
			|| (str[end] == '$' && (ft_isalnum(str[end + 1]) == 0))))
	{
		if (str[end] == '$')
			end++;
		while (str[end] && str[end] != '$')
			end++;
		part = ft_substr(str, start, (size_t)(end - start));
		if (!part)
			return (-1);
		mini->temp_cdq = add_to_array(mini->temp_cdq, part);
		if (!mini->temp_cdq)
			return (free(part), -1);
		free(part);
		return (end);
	}
	return (end);
}

int	extract_cdq(t_shell *mini, char *str)
{
	int	start;
	int	end;

	start = 0;
	end = 0;
	while (str[end])
	{
		end = extract_dollar_cdq(str, start, end, mini);
		if (end == -1)
			return (throw_error(mini, MALLOC));
		start = end;
		end = extract_rest2_cdq(str, start, end, mini);
		if (end == -1)
			return (throw_error(mini, MALLOC));
		start = end;
	}
	return (0);
}

int	convert_in_cdq(t_shell *mini, int i)
{
	while (mini->temp_cdq[i])
	{
		if (has_dollar(mini->temp_cdq[i]) == 0)
		{
			mini->new_temp_str = join_value(mini, mini->temp_cdq[i],
					mini->new_temp_str);
			if (!mini->new_temp_str)
				return (-1);
		}
		else
		{
			mini->new_temp_str = ft_strjoin_gnl(mini->new_temp_str,
					mini->temp_cdq[i], -1, 0);
			if (!mini->new_temp_str)
				return (-1);
		}
		i++;
	}
	return (0);
}

int	extract_from_cdq(t_shell *mini, int i)
{
	mini->temp_cdq = malloc(1 * sizeof(char *));
	if (!mini->temp_cdq)
		return (-1);
	mini->temp_cdq[0] = NULL;
	if (extract_cdq(mini, mini->temp[i]) == -1)
		return (-1);
	if (convert_in_cdq(mini, 0) == -1)
		return (-1);
	free_env(&mini->temp_cdq);
	return (0);
}
