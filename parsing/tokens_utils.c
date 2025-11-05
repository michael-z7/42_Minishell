/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokens_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtrojano <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/29 20:23:33 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/04 20:27:02 by mtrojano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	check_if_closed(char *str, int i)
{
	char	quote;

	quote = str[i];
	i++;
	if (!str[i])
		return (-1);
	while (str[i])
	{
		if (str[i] == quote)
			return (0);
		i++;
	}
	return (-1);
}

int	check_if_double_sign(char *str, int pos)
{
	int		len;
	char	sign;

	len = 1;
	sign = str[pos];
	if (str[pos + 1] && str[pos + 1] == sign)
		len = 2;
	return (len);
}

int	is_more_than_two(char *str, int pos, char sign)
{
	if (str[pos + 1] && str[pos + 1] == '>' && sign == '>'
		&& str[pos + 2] && str[pos + 2] == '>')
		return (0);
	else if (pos > 0 && str[pos - 1] == '>' && sign == '>'
		&& str[pos + 1] && str[pos + 1] == '>')
		return (0);
	else if (pos > 1 && str[pos - 1] == '>' && sign == '>'
		&& str[pos - 2] == '>')
		return (0);
	else if (str[pos + 1] && str[pos + 1] == '<' && sign == '<'
		&& str[pos + 2] && str[pos + 2] == '<')
		return (0);
	else if (pos > 0 && str[pos - 1] == '<' && sign == '<'
		&& str[pos + 1] && str[pos + 1] == '<')
		return (0);
	else if (pos > 1 && str[pos - 1] == '<' && sign == '<'
		&& str[pos - 2] == '<')
		return (0);
	return (-1);
}

int	is_sign(char *str, int pos)
{
	char	sign;

	sign = str[pos];
	if ((str[pos + 1] && str[pos + 1] == '|' && sign == '|')
		|| (pos > 0 && str[pos - 1] && str[pos - 1] == '|' && sign == '|'))
		return (-1);
	else if ((sign == '>' || sign == '<')
		&& is_more_than_two(str, pos, sign) == 0)
		return (-1);
	else if (sign == '|' || sign == '<' || sign == '>')
		return (0);
	return (-1);
}

int	init_tokens(t_shell *mini)
{
	mini->valid_sign_id = malloc(1 * sizeof(int));
	if (!mini->valid_sign_id)
		return (throw_error(mini, MALLOC));
	mini->valid_sign_id[0] = -1;
	mini->tokens = malloc(1 * sizeof(char *));
	if (!mini->tokens)
		return (throw_error(mini, MALLOC));
	mini->tokens[0] = NULL;
	mini->temp = malloc(1 * sizeof(char *));
	if (!mini->temp)
		return (throw_error(mini, MALLOC));
	mini->temp[0] = NULL;
	mini->conv_tkns = malloc(1 * sizeof(char *));
	if (!mini->conv_tkns)
		return (throw_error(mini, MALLOC));
	mini->conv_tkns[0] = NULL;
	mini->new_valid_id = malloc(1 * sizeof(int));
	if (!mini->new_valid_id)
		return (throw_error(mini, MALLOC));
	mini->new_valid_id[0] = -1;
	return (0);
}
