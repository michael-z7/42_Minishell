/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mehmeyil <mehmeyil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/06 22:57:30 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/22 17:44:26 by mehmeyil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	execute_env(t_shell *mini)
{
	int	i;

	i = 0;
	if (mini->av[1])
	{
		ft_putstr_fd("Arguments/options not allowed\n", 2);
		return (-1);
	}
	while (mini->env[i])
	{
		if (ft_strchr(mini->env[i], '='))
			printf("%s\n", mini->env[i]);
		i++;
	}
	return (0);
}
