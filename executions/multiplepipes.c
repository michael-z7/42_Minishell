/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   multiplepipes.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mehmeyil <mehmeyil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/13 20:55:23 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/20 21:58:48 by mehmeyil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	close_pipes_parent(t_shell *mini, int pos)
{
	if (pos == 0)
		close(mini->pipe_even[1]);
	else if (mini->commands[pos + 1])
	{
		if (pos % 2 != 0)
		{
			close(mini->pipe_even[0]);
			close(mini->pipe_odd[1]);
		}
		else
		{
			close(mini->pipe_odd[0]);
			close(mini->pipe_even[1]);
		}
	}
	else
	{
		if (pos % 2 != 0)
			close(mini->pipe_even[0]);
		else
			close(mini->pipe_odd[0]);
	}
}

int	create_pipes(t_shell *mini, int pos)
{
	if (mini->commands[pos + 1] != NULL)
	{
		if (pos % 2 == 0)
		{
			if (pipe(mini->pipe_even) == -1)
				return (-1);
		}
		else
		{
			if (pipe(mini->pipe_odd) == -1)
				return (-1);
		}
	}
	return (0);
}

void	execute_child_process(t_shell *mini, int pos)
{
	errno = 0;
	signal(SIGQUIT, SIG_DFL);
	signal(SIGINT, SIG_DFL);
	if (mini->av[0] == NULL)
		another_av_check(mini, pos);
	if (pos == 0)
	{
		first(mini);
		if (!mini->full_cmd)
		{
			free_all(mini);
			exit(127);
		}
		free_all_for_child(mini);
		execve(mini->full_cmd, mini->av, mini->env);
		exit(errno);
	}
	else if (pos > 0 && mini->commands[pos + 1])
		middle(mini, pos);
	else
		last(mini, pos);
}

int	while_loop_with_execution(t_shell *mini, int pos)
{
	int	pid;

	while (mini->commands[++pos])
	{
		if (prepare(mini, pos) == -1 && check_error(mini) == 1)
			return (-1);
		else
		{
			if (create_pipes(mini, pos) == -1)
				return (throw_error(mini, "pipe"));
			pid = fork();
			mini->pids = add_id(mini->pids, pid);
			if (!mini->pids)
				return (throw_error(mini, MALLOC));
			if (pid == -1)
				return (throw_error(mini, "fork"));
			if (pid == 0)
				execute_child_process(mini, pos);
			close_pipes_parent(mini, pos);
		}
	}
	return (0);
}

int	pipeline(t_shell *mini, int pos)
{
	int	i;

	i = 0;
	if (init_pids(mini) == -1)
		return (throw_error(mini, MALLOC));
	if (while_loop_with_execution(mini, pos) == -1)
		return (-1);
	while (mini->pids[i] != -1)
	{
		waitpid(mini->pids[i], &mini->status, 0);
		check_signals_and_exit(mini);
		i++;
	}
	return (0);
}
