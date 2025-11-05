/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ins.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtrojano <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/20 11:12:51 by mehmeyil          #+#    #+#             */
/*   Updated: 2024/04/22 23:01:15 by mtrojano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	duplicate_og_stdin(t_shell *mini, int place)
{
	if (place == PARENT)
	{
		mini->og_stdin = dup(STDIN_FILENO);
		if (mini->og_stdin == -1)
			return (-1);
	}
	return (0);
}

int	get_type_ins(t_shell *mini, int k, int option)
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

int	create_files_ins(t_shell *mini)
{
	int	k;
	int	fd;

	k = 0;
	while (mini->ins[k + 1])
	{
		if (get_type_ins(mini, k, 0) == SMALLER)
		{
			fd = open(mini->ins[k + 1], O_RDONLY);
			if (fd == -1)
				return (throw_error(mini, mini->ins[k + 1]), -1);
		}
		else if (get_type_ins(mini, k, 0) == HEREDOC)
		{
			fd = execute_heredoc(mini, mini->ins[k + 1]);
			if (fd == -1)
				return (-1);
		}
		k++;
		if (mini->ins[k + 1])
			close(fd);
	}
	return (fd);
}

int	execute_ins(t_shell *mini, int place)
{
	if (!mini->ins[0])
		return (0);
	if (duplicate_og_stdin(mini, place) == -1)
		return (-1);
	mini->filein = create_files_ins(mini);
	if (mini->filein == -1)
	{
		if (place == PARENT)
			return (close(mini->og_stdin), -1);
		exit(mini->exit_stat);
	}
	if (dup2(mini->filein, STDIN_FILENO) == -1)
	{
		throw_error(mini, "dup2");
		if (place == PARENT)
			return (close(mini->og_stdin), -1);
		exit(mini->exit_stat);
	}
	close(mini->filein);
	unlink("temp.txt");
	mini->stdin_check = 1;
	return (0);
}
