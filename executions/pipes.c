/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipes.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtrojano <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/09 18:51:42 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/19 19:00:40 by mtrojano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	prepare_pipes_for_last(t_shell *mini, int pos)
{
	if (pos % 2 == 0)
	{
		if (mini->ins[0] == NULL)
		{
			if (dup2(mini->pipe_odd[0], STDIN_FILENO) == -1)
				return (close(mini->pipe_odd[0]), -1);
		}
		close(mini->pipe_odd[0]);
	}
	else
	{
		if (mini->ins[0] == NULL)
		{
			if (dup2(mini->pipe_even[0], STDIN_FILENO) == -1)
				return (close(mini->pipe_even[0]), -1);
		}
		close(mini->pipe_even[0]);
	}
	return (0);
}

int	middle_odd(t_shell *mini)
{
	close(mini->pipe_odd[0]);
	if (mini->ins[0] == NULL)
	{
		if (dup2(mini->pipe_even[0], STDIN_FILENO) == -1)
			return (close(mini->pipe_even[0]), close(mini->pipe_odd[1]), -1);
	}
	close(mini->pipe_even[0]);
	if (mini->outs[0] == NULL)
	{
		if (dup2(mini->pipe_odd[1], STDOUT_FILENO) == -1)
			return (close(mini->pipe_odd[1]), -1);
	}
	close(mini->pipe_odd[1]);
	return (0);
}

int	middle_even(t_shell *mini)
{
	close(mini->pipe_even[0]);
	if (mini->ins[0] == NULL)
	{
		if (dup2(mini->pipe_odd[0], STDIN_FILENO) == -1)
			return (close(mini->pipe_odd[0]), close(mini->pipe_even[1]), -1);
	}
	close(mini->pipe_odd[0]);
	if (mini->outs[0] == NULL)
	{
		if (dup2(mini->pipe_even[1], STDOUT_FILENO) == -1)
			return (close(mini->pipe_even[1]), -1);
	}
	close(mini->pipe_even[1]);
	return (0);
}

int	prepare_pipes_for_middle(t_shell *mini, int pos)
{
	if (pos % 2 == 0)
	{
		if (middle_even(mini) == -1)
			return (-1);
	}
	if (pos % 2 != 0)
	{
		if (middle_odd(mini) == -1)
			return (-1);
	}
	return (0);
}
