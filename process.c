/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtrojano <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/18 21:32:58 by mehmeyil          #+#    #+#             */
/*   Updated: 2024/04/23 17:27:18 by mtrojano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	set_fllcmd(t_shell *mini)
{
	mini->full_cmd = ft_strjoin_gnl(mini->full_cmd, mini->av[0], -1, 0);
	if (!mini->full_cmd)
		return (-1);
	return (0);
}

int	get_command(t_shell *mini, int i)
{
	char	*tmp;

	mini->cmd_404 = NO;
	free_str(&mini->full_cmd);
	if (!mini->av[0] || !mini->command_paths)
		return (0);
	while (mini->command_paths[++i] && ft_strchr(mini->av[0], '/') == 0
		&& check_dots(mini) == 0)
	{
		tmp = ft_strjoin(mini->command_paths[i], "/");
		if (!tmp)
			return (-1);
		mini->full_cmd = ft_strjoin(tmp, mini->av[0]);
		if (!mini->full_cmd)
			return (free(tmp), -1);
		free (tmp);
		if (access(mini->full_cmd, X_OK) == 0)
			return (0);
		free_str(&mini->full_cmd);
	}
	if (access(mini->av[0], X_OK) == 0 && check_dots(mini) == 0)
		return (set_fllcmd(mini));
	mini->cmd_404 = YES;
	return (-1);
}

int	prepare(t_shell *mini, int pos)
{
	if (create_av(mini, pos) == -1)
		return (throw_error(mini, MALLOC));
	if (!mini->av[0])
		return (0);
	if (is_builtin(mini->av[0]) != NO)
		return (0);
	if (check_and_get_command(mini) == -1)
		return (-1);
	return (0);
}

int	check_and_execute(t_shell *mini)
{
	int	pid;

	if (is_builtin(mini->av[0]) == YES)
	{
		if (execute_builtin(mini) == -1)
			return (-1);
		return (0);
	}
	pid = fork();
	if (pid == -1)
		return (throw_error(mini, "fork"));
	else if (pid == 0)
		execute_command(mini);
	waitpid(pid, &mini->status, 0);
	check_signals_and_exit(mini);
	return (0);
}

int	execute_special_command(t_shell *mini)
{
	if (!mini->commands[1])
	{
		if (prepare(mini, 0) == -1)
			return (-1);
		if (check_and_execute(mini) == -1)
			return (-1);
	}
	else
	{
		if (pipeline(mini, -1) == -1)
			return (-1);
	}
	return (0);
}
