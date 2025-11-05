/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mehmeyil <mehmeyil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/24 06:03:03 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/20 21:58:51 by mehmeyil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	see_what_is_goin_on(t_shell *mini, int i)
{
	if (get_type(mini, i) == get_type(mini, (i + 1)))
		return (-1);
	if (get_type(mini, (i + 1)) == PIPE)
		return (-1);
	return (0);
}

int	last_syntax_check1(t_shell *mini)
{
	ft_putstr_fd("syntax error near unexpected token `|'\n", 2);
	mini->exit_stat = 2;
	return (-1);
}

int	last_syntax_check(t_shell *mini)
{
	ft_putstr_fd("syntax error near unexpected token `newline'\n", 2);
	mini->exit_stat = 2;
	return (-1);
}

int	syntax_errors(t_shell *mini)
{
	int	i;

	i = 0;
	while (mini->tokens[i])
	{
		if (i == 0 && get_type(mini, i) == PIPE)
			return (last_syntax_check1(mini));
		if (get_type(mini, i) != STR && !mini->tokens[i + 1])
		{
			if (get_type(mini, i) == PIPE)
				return (last_syntax_check1(mini));
			return (last_syntax_check(mini));
		}
		else if (get_type(mini, i) != STR && mini->tokens[i + 1]
			&& get_type(mini, (i + 1)) != STR)
		{
			if (see_what_is_goin_on(mini, i) == -1)
				return (last_syntax_check(mini));
		}
		i++;
	}
	return (0);
}

int	parse_all(t_shell *mini)
{
	if (create_tokens(mini) == -1)
		return (-1);
	if (validate_sign(mini) == -1)
		return (-1);
	if (syntax_errors(mini) == -1)
		return (-1);
	if (convert_all(mini) == -1)
		return (-1);
	if (extract_commands(mini, 0, 0) == -1)
		return (throw_error(mini, MALLOC), -1);
	return (0);
}
