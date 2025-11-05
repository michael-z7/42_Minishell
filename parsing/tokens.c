/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokens.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtrojano <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/24 13:04:20 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/03 17:43:46 by mtrojano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	**add_to_array(char **arr, char *str)
{
	char	**temp;
	int		size;

	size = 0;
	if (!str)
		return (arr);
	while (arr[size])
		size++;
	temp = malloc((size + 2) * sizeof(char *));
	if (!temp)
		return (free_env(&arr), NULL);
	size = 0;
	while (arr[size])
	{
		temp[size] = ft_strdup(arr[size]);
		if (!temp[size])
			return (free_env(&arr), free_env(&temp), NULL);
		size++;
	}
	temp[size] = ft_strdup(str);
	if (!temp[size])
		return (free_env(&arr), free_env(&temp), NULL);
	temp[size + 1] = NULL;
	free_env(&arr);
	return (temp);
}

int	get_end(char *str, int end)
{
	if (str[end] && is_sign(str, end) == 0)
	{
		end += check_if_double_sign(str, end);
		return (end);
	}
	while (str[end] && str[end] != ' '
		&& is_sign(str, end) == -1)
	{
		if (unclosed_q(str, end) == -1)
			end += move_to_the_end_of_quote(str, end);
		end++;
	}
	return (end);
}

int	split_input_by_space(t_shell *mini, int start, int end)
{
	char	*str_to_add;

	while (mini->input_str[start])
	{
		while (mini->input_str[start] == ' ')
			start++;
		if (mini->input_str[start] == '\0' && mini->input_str[start - 1] == ' ')
			return (0);
		end = start;
		end = get_end(mini->input_str, end);
		str_to_add = ft_substr(mini->input_str, start, (end - start));
		if (!str_to_add)
			return (-1);
		start = end;
		mini->tokens = add_to_array(mini->tokens, str_to_add);
		if (!mini->tokens)
			return (free(str_to_add), -1);
		free(str_to_add);
	}
	return (0);
}

int	create_tokens(t_shell *mini)
{
	int		start;
	int		end;

	start = 0;
	end = 0;
	if (init_tokens(mini) == -1)
		return (-1);
	if (split_input_by_space(mini, start, end) == -1)
		return (throw_error(mini, MALLOC));
	return (0);
}
