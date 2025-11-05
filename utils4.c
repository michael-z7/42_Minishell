/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils4.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtrojano <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/18 18:14:58 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/22 20:24:29 by mtrojano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./minishell.h"

int	init_pids(t_shell *mini)
{
	free_int(&mini->pids);
	mini->pids = malloc(1 * sizeof(int));
	if (!mini->pids)
		return (-1);
	mini->pids[0] = -1;
	return (0);
}

void	middle_check(t_shell *mini, int pos)
{
	if (pos % 2 == 0)
	{
		close(mini->pipe_even[0]);
		close(mini->pipe_odd[0]);
		close(mini->pipe_even[1]);
	}
	else if (pos % 2 != 0)
	{
		close(mini->pipe_odd[0]);
		close(mini->pipe_even[0]);
		close(mini->pipe_odd[1]);
	}
	execute_ins(mini, CHILD);
	execute_outs(mini, CHILD);
	free_all(mini);
	exit(mini->exit_stat);
}

void	another_av_check(t_shell *mini, int pos)
{
	if (pos == 0)
	{
		close(mini->pipe_even[0]);
		close(mini->pipe_even[1]);
		execute_ins(mini, CHILD);
		execute_outs(mini, CHILD);
		free_all(mini);
		exit(mini->exit_stat);
	}
	else if (pos > 0 && mini->commands[pos + 1])
		middle_check(mini, pos);
	else
	{
		if (pos % 2 == 0)
			close(mini->pipe_odd[0]);
		else
			close(mini->pipe_even[0]);
		execute_ins(mini, CHILD);
		execute_outs(mini, CHILD);
		free_all(mini);
		exit(mini->exit_stat);
	}
}
