/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution_order.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mehmeyil <mehmeyil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/14 00:39:08 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/20 21:58:49 by mehmeyil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	first(t_shell *mini)
{
	execute_ins(mini, CHILD);
	close(mini->pipe_even[0]);
	if (mini->outs[0] == NULL && mini->av[0] != NULL)
	{
		if (dup2(mini->pipe_even[1], STDOUT_FILENO) == -1)
		{
			close(mini->pipe_even[1]);
			throw_error(mini, "pipe");
			exit(mini->exit_stat);
		}
	}
	close(mini->pipe_even[1]);
	execute_outs(mini, CHILD);
	if (is_builtin(mini->av[0]) == YES)
	{
		execute_builtins(mini);
		if (check_error(mini) == 0)
			mini->exit_stat = 0;
		free_all(mini);
		exit(mini->exit_stat);
	}
}

void	middle(t_shell *mini, int pos)
{
	execute_ins(mini, CHILD);
	if (prepare_pipes_for_middle(mini, pos) == -1)
	{
		throw_error(mini, "pipe");
		free_all(mini);
		exit(mini->exit_stat);
	}
	execute_outs(mini, CHILD);
	if (is_builtin(mini->av[0]) == YES)
	{
		execute_builtins(mini);
		if (check_error(mini) == 0)
			mini->exit_stat = 0;
		free_all(mini);
		exit(mini->exit_stat);
	}
	if (!mini->full_cmd)
	{
		free_all(mini);
		exit(127);
	}
	free_all_for_child(mini);
	execve(mini->full_cmd, mini->av, mini->env);
	exit(errno);
}

void	last(t_shell *mini, int pos)
{
	if (prepare_pipes_for_last(mini, pos) == -1)
	{
		throw_error(mini, "pipe");
		free_all(mini);
		exit(mini->exit_stat);
	}
	execute_ins(mini, CHILD);
	execute_outs(mini, CHILD);
	if (is_builtin(mini->av[0]) == YES)
	{
		execute_builtins(mini);
		if (check_error(mini) == 0)
			mini->exit_stat = 0;
		free_all(mini);
		exit(mini->exit_stat);
	}
	if (!mini->full_cmd)
	{
		free_all(mini);
		exit(127);
	}
	free_all_for_child(mini);
	execve(mini->full_cmd, mini->av, mini->env);
	exit(errno);
}
