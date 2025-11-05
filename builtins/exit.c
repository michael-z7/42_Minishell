/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtrojano <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/06 22:57:12 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/20 03:14:07 by mtrojano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	check_argument(char *arg)
{
	int	i;

	i = 0;
	if (arg == NULL)
		return (0);
	while (arg[i])
	{
		if (arg[0] == '-' || arg[0] == '+')
			i++;
		else if (ft_isdigit(arg[i]) == 1)
			i++;
		else
			return (-1);
	}
	return (0);
}

int	verify_command(t_shell *mini)
{
	int	given_exit_stat;

	given_exit_stat = 0;
	if (mini->av[1] && check_argument(mini->av[1]) == 0)
	{
		if (mini->av[2])
		{
			mini->exit_stat = 1;
			mini->exit_flag = 1;
			return (throw_error_bi(mini, "exit\nexit: too many arguments"), 0);
		}
		else
		{
			given_exit_stat = ft_atoi(mini->av[1]);
			if (given_exit_stat < 0)
				given_exit_stat += 256;
			printf("exit\n");
			free_all(mini);
			exit(given_exit_stat);
		}
	}
	return (-2);
}

int	execute_exit(t_shell *mini)
{
	if (verify_command(mini) == 0)
		return (0);
	else if (mini->av[1] && check_argument(mini->av[1]) == -1)
	{
		exit_error(mini, 1);
		free_all(mini);
		printf("exit\n");
		exit(2);
	}
	else
	{
		free_all(mini);
		printf("exit\n");
		exit(mini->exit_stat);
	}
	return (0);
}
