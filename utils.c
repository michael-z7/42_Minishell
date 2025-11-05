/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtrojano <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/18 21:28:54 by mehmeyil          #+#    #+#             */
/*   Updated: 2024/04/23 17:27:18 by mtrojano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	throw_error(t_shell *mini, char *err)
{
	perror(err);
	mini->exit_stat = 1;
	mini->error = 1;
	return (-1);
}

int	throw_error_bi(t_shell *mini, char *err)
{
	write(2, err, ft_strlen(err));
	write(1, "\n", 1);
	mini->exit_stat = 1;
	mini->error = 1;
	return (-1);
}

int	check_error(t_shell *mini)
{
	if (mini->error == 1)
	{
		mini->error = 0;
		return (1);
	}
	return (0);
}

int	execute_builtin(t_shell *mini)
{
	if (execute_ins(mini, PARENT) == -1)
		return (-1);
	if (execute_outs(mini, PARENT) == -1)
		return (-1);
	if (execute_builtins(mini) == -1)
	{
		reset_stdinout(mini);
		return (-1);
	}
	reset_stdinout(mini);
	if (check_error(mini) == 0)
		mini->exit_stat = 0;
	return (0);
}

void	execute_command(t_shell *mini)
{
	signal(SIGQUIT, SIG_DFL);
	signal(SIGINT, SIG_DFL);
	execute_ins(mini, CHILD);
	execute_outs(mini, CHILD);
	if (!mini->av[0])
	{
		free_all(mini);
		exit(mini->exit_stat);
	}
	free_all_for_child(mini);
	if (!mini->full_cmd)
	{
		free_all(mini);
		exit(mini->exit_stat);
	}
	if (execve(mini->full_cmd, mini->av, mini->env) == -1)
		exit(errno);
}
