/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mehmeyil <mehmeyil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/12 21:33:03 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/16 22:52:33 by mehmeyil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	extract_dollar_heredoc(char *str, int start, int end, t_shell *mini)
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
		mini->heredoc_tmp = add_to_array(mini->heredoc_tmp, part);
		if (!mini->heredoc_tmp)
			return (free(part), -1);
		free(part);
		return (end);
	}
	return (end);
}

int	extract_rest2_heredoc(char *str, int start, int end, t_shell *mini)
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
		mini->heredoc_tmp = add_to_array(mini->heredoc_tmp, part);
		if (!mini->heredoc_tmp)
			return (free(part), -1);
		free(part);
		return (end);
	}
	return (end);
}

int	extract_from_heredoc_line(t_shell *mini, char *str)
{
	int	start;
	int	end;

	start = 0;
	end = 0;
	while (str[end])
	{
		end = extract_dollar_heredoc(str, start, end, mini);
		if (end == -1)
			return (throw_error(mini, MALLOC));
		start = end;
		end = extract_rest2_heredoc(str, start, end, mini);
		if (end == -1)
			return (throw_error(mini, MALLOC));
		start = end;
	}
	return (0);
}

int	convert_in_heredoc(t_shell *mini, int i)
{
	while (mini->heredoc_tmp[i])
	{
		if (has_dollar(mini->heredoc_tmp[i]) == 0)
		{
			mini->new_temp_str = join_value(mini, mini->heredoc_tmp[i],
					mini->new_temp_str);
			if (!mini->new_temp_str)
				return (throw_error(mini, MALLOC));
		}
		else
		{
			mini->new_temp_str = ft_strjoin_gnl(mini->new_temp_str,
					mini->heredoc_tmp[i], -1, 0);
			if (!mini->new_temp_str)
				return (throw_error(mini, MALLOC));
		}
		i++;
	}
	return (0);
}

int	expand_in_heredoc(t_shell *mini)
{
	int	i;

	i = 0;
	while (mini->heredoc_read[i])
	{
		free_str(&mini->new_temp_str);
		if (extract_from_heredoc_line(mini, mini->heredoc_read[i]) == -1)
			return (-1);
		if (convert_in_heredoc(mini, 0) == -1)
			return (-1);
		mini->heredoc_final = add_to_array(mini->heredoc_final,
				mini->new_temp_str);
		if (!mini->heredoc_final)
			return (throw_error(mini, MALLOC));
		free_env(&mini->heredoc_tmp);
		mini->heredoc_tmp = malloc(1 * sizeof(char *));
		if (!mini->heredoc_tmp)
			return (throw_error(mini, MALLOC));
		mini->heredoc_tmp[0] = NULL;
		i++;
	}
	free_env(&mini->heredoc_read);
	return (0);
}
