/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   outs.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtrojano <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/15 23:18:51 by mehmeyil          #+#    #+#             */
/*   Updated: 2024/04/19 17:47:56 by mtrojano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	duplicate_og_stdout(t_shell *mini, int place)
{
	if (place == PARENT)
	{
		mini->og_stdout = dup(STDOUT_FILENO);
		if (mini->og_stdout == -1)
			return (-1);
	}
	return (0);
}

int	get_type_outs(t_shell *mini, int k, int option)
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

int	create_files(t_shell *mini)
{
	int	k;
	int	fd;

	k = 0;
	while (mini->outs[k + 1])
	{
		if (get_type_outs(mini, k, 1) == APPEND)
		{
			fd = open(mini->outs[k + 1], O_WRONLY
					| O_CREAT | O_APPEND, 0644);
			if (fd == -1)
				return (throw_error(mini, "open"));
		}
		else if (get_type_outs(mini, k, 1) == GREATER)
		{
			fd = open(mini->outs[k + 1], O_TRUNC
					| O_CREAT | O_WRONLY, 0644);
			if (fd == -1)
				return (throw_error(mini, "open"));
		}
		k++;
		if (mini->outs[k + 1])
			close(fd);
	}
	return (fd);
}

int	execute_outs(t_shell *mini, int place)
{
	if (!mini->outs[0])
		return (0);
	if (duplicate_og_stdout(mini, place) == -1)
		return (-1);
	mini->fileout = create_files(mini);
	if (mini->fileout == -1)
	{
		if (place == PARENT)
			return (close(mini->og_stdout), -1);
		exit(mini->exit_stat);
	}
	if (dup2(mini->fileout, STDOUT_FILENO) == -1)
	{
		throw_error(mini, "dup2");
		if (place == PARENT)
			return (close(mini->og_stdout), -1);
		exit(mini->exit_stat);
	}
	close(mini->fileout);
	mini->stdout_check = 1;
	return (0);
}
