/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils5.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtrojano <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/22 20:23:37 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/22 20:24:27 by mtrojano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./minishell.h"

int	check_dots(t_shell *mini)
{
	int	i;

	i = 0;
	while (mini->av[0][i])
	{
		if (mini->av[0][i] != '.' && mini->av[0][i] != '/')
			return (0);
		else
			i++;
	}
	return (-1);
}

int	check_dot_slash(t_shell *mini)
{
	int	i;

	i = 0;
	if (ft_strchr(mini->av[0], '/') == 0)
		return (-1);
	while (mini->av[0][i])
	{
		if (mini->av[0][i] == '.' || mini->av[0][i] == '/')
			i++;
		else
			return (-1);
	}
	i = 0;
	while (mini->av[0][i])
	{
		if (mini->av[0][i] == '.'
			&& mini->av[0][i + 1] && mini->av[0][i + 1] == '.'
			&& mini->av[0][i + 2] && mini->av[0][i + 2] == '.')
			return (-1);
		i++;
	}
	return (0);
}

void	check_format_and_print_msg(t_shell *mini)
{
	if (ft_strlen(mini->av[0]) == 1 && mini->av[0][0] == '.')
	{
		write(2, ".: usage: . filename [arguments]\n", 34);
		mini->exit_stat = 2;
	}
	else if (check_dot_slash(mini) == 0)
	{
		ft_putstr_fd(mini->av[0], 2);
		ft_putstr_fd(": Is a directory\n", 2);
		mini->exit_stat = 126;
	}
	else if (ft_strchr(mini->av[0], '/') == 0)
	{
		ft_putstr_fd(mini->av[0], 2);
		ft_putstr_fd(": command not found\n", 2);
		mini->exit_stat = 127;
	}
	else
	{
		ft_putstr_fd(mini->av[0], 2);
		ft_putstr_fd(": No such file or directory\n", 2);
		mini->exit_stat = 127;
	}
}
