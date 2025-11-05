/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtrojano <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/31 11:49:17 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/18 22:47:24 by mtrojano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_builtin(char *str)
{
	if (ft_strcmp(str, "echo") == 0)
		return (YES);
	if (ft_strcmp(str, "cd") == 0)
		return (YES);
	if (ft_strcmp(str, "pwd") == 0)
		return (YES);
	if (ft_strcmp(str, "export") == 0)
		return (YES);
	if (ft_strcmp(str, "unset") == 0)
		return (YES);
	if (ft_strcmp(str, "env") == 0)
		return (YES);
	if (ft_strcmp(str, "exit") == 0)
		return (YES);
	return (NO);
}

int	execute_builtins(t_shell *mini)
{
	if (ft_strcmp(mini->av[0], "cd") == 0)
		if (execute_cd(mini) == -1)
			return (-1);
	if (ft_strcmp(mini->av[0], "echo") == 0)
		execute_echo(mini);
	if (ft_strcmp(mini->av[0], "pwd") == 0)
		if (execute_pwd(mini) == -1)
			return (-1);
	if (ft_strcmp(mini->av[0], "exit") == 0)
		execute_exit(mini);
	if (ft_strcmp(mini->av[0], "env") == 0)
		if (execute_env(mini) == -1)
			return (-1);
	if (ft_strcmp(mini->av[0], "export") == 0)
		if (execute_export(mini) == -1)
			return (-1);
	if (ft_strcmp(mini->av[0], "unset") == 0)
		if (execute_unset(mini) == -1)
			return (-1);
	return (0);
}
