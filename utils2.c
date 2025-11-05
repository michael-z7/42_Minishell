/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtrojano <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/13 10:11:07 by mehmeyil          #+#    #+#             */
/*   Updated: 2024/04/17 18:04:14 by mtrojano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	reset_stdinout(t_shell *mini)
{
	if (mini->stdin_check == 1)
	{
		dup2(mini->og_stdin, STDIN_FILENO);
		mini->stdin_check = 0;
	}
	if (mini->stdout_check == 1)
	{
		dup2(mini->og_stdout, STDOUT_FILENO);
		mini->stdout_check = 0;
	}
}

int	get_type(t_shell *mini, int index)
{
	if (check_if_valid(mini, index) == YES)
	{
		if (ft_strcmp(mini->tokens[index], ">>") == 0)
			return (APPEND);
		if (ft_strcmp(mini->tokens[index], ">") == 0)
			return (GREATER);
		if (ft_strcmp(mini->tokens[index], "<<") == 0)
			return (HEREDOC);
		if (ft_strcmp(mini->tokens[index], "<") == 0)
			return (SMALLER);
		if (ft_strcmp(mini->tokens[index], "|") == 0)
			return (PIPE);
	}
	return (STR);
}

int	get_type_ins_outs(t_shell *mini, int k, int option)
{
	if (option == 1)
	{
		if (ft_strcmp(mini->outs[k], ">>") == 0)
			return (APPEND);
		if (ft_strcmp(mini->outs[k], ">") == 0)
			return (GREATER);
	}
	else
	{
		if (ft_strcmp(mini->ins[k], "<<") == 0)
			return (HEREDOC);
		if (ft_strcmp(mini->ins[k], "<") == 0)
			return (SMALLER);
	}
	return (0);
}

int	find_index(t_shell *mini, int pos, int i)
{
	int	index;
	int	x;

	x = 0;
	index = 0;
	if (pos == 0)
		index = i;
	else if (pos > 0)
	{
		while (x < pos)
		{
			index += get_env_size(mini->commands[x]);
			x++;
		}
		index += pos;
		index += i;
	}
	return (index);
}

int	get_type_cmd(t_shell *mini, int pos, int i)
{
	int	index;

	index = find_index(mini, pos, i);
	if (check_if_valid(mini, index) == YES)
	{
		if (ft_strcmp(mini->tokens[index], ">>") == 0)
			return (APPEND);
		if (ft_strcmp(mini->tokens[index], ">") == 0)
			return (GREATER);
		if (ft_strcmp(mini->tokens[index], "<<") == 0)
			return (HEREDOC);
		if (ft_strcmp(mini->tokens[index], "<") == 0)
			return (SMALLER);
		if (ft_strcmp(mini->tokens[index], "|") == 0)
			return (PIPE);
	}
	return (STR);
}
