/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prep_for_conv_and_sep.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtrojano <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/16 19:31:17 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/04 20:50:17 by mtrojano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	extract_single(char *str, int start, int end, t_shell *mini)
{
	char	*part;

	if (str[end] && str[end] == '\'' && check_if_closed(str, end) == 0)
	{
		end++;
		while (str[end] != '\'')
			end++;
		end++;
		part = ft_substr(str, start, (size_t)(end - start));
		if (!part)
			return (-1);
		mini->temp = add_to_array(mini->temp, part);
		if (!mini->temp)
			return (free(part), -1);
		free(part);
		return (end);
	}
	return (end);
}

int	extract_double(char *str, int start, int end, t_shell *mini)
{
	char	*part;

	if (str[end] && str[end] == '"' && check_if_closed(str, end) == 0)
	{
		end++;
		while (str[end] != '"')
			end++;
		end++;
		part = ft_substr(str, start, (size_t)(end - start));
		if (!part)
			return (-1);
		mini->temp = add_to_array(mini->temp, part);
		if (!mini->temp)
			return (free(part), -1);
		free(part);
		return (end);
	}
	return (end);
}

int	extract_dollar(char *str, int start, int end, t_shell *mini)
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
		mini->temp = add_to_array(mini->temp, part);
		if (!mini->temp)
			return (free(part), -1);
		free(part);
		return (end);
	}
	return (end);
}

int	extract_rest2(char *str, int start, int end, t_shell *mini)
{
	char	*part;

	if (str[end] && unclosed_q(str, end) == 0 && (str[end] != '$'
			|| (str[end] == '$' && (ft_isalnum(str[end + 1]) == 0))))
	{
		if (str[end] == '$')
			end++;
		while (str[end] && unclosed_q(str, end) == 0 && str[end] != '$')
			end++;
		part = ft_substr(str, start, (size_t)(end - start));
		if (!part)
			return (-1);
		mini->temp = add_to_array(mini->temp, part);
		if (!mini->temp)
			return (free(part), -1);
		free(part);
		return (end);
	}
	return (end);
}

int	prepare_for_var_convert_and_sep(t_shell *mini, int i)
{
	int	start;
	int	end;

	start = 0;
	end = 0;
	while (mini->tokens[i][end])
	{
		end = extract_single(mini->tokens[i], start, end, mini);
		if (end == -1)
			return (throw_error(mini, MALLOC));
		start = end;
		end = extract_double(mini->tokens[i], start, end, mini);
		if (end == -1)
			return (throw_error(mini, MALLOC));
		start = end;
		end = extract_dollar(mini->tokens[i], start, end, mini);
		if (end == -1)
			return (throw_error(mini, MALLOC));
		start = end;
		end = extract_rest2(mini->tokens[i], start, end, mini);
		if (end == -1)
			return (throw_error(mini, MALLOC));
		start = end;
	}
	return (0);
}
