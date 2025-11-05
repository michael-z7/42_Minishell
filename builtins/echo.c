/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtrojano <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/06 22:55:24 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/12 16:44:04 by mtrojano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	option_n(char *option)
{
	int	i;

	i = 0;
	if (option[i] != '-')
		return (-1);
	i++;
	if (!option[i])
		return (-1);
	while (option[i])
	{
		if (option[i] != 'n')
			return (-1);
		i++;
	}
	return (0);
}

void	print_text(t_shell *mini, int format)
{
	int	i;

	i = 1;
	if (format == 1)
		i++;
	while (mini->av[i])
	{
		printf("%s", mini->av[i]);
		i++;
		if (mini->av[i])
			printf(" ");
	}
	if (format == 2)
		printf("\n");
}

int	execute_echo(t_shell *mini)
{
	if (mini->av[1])
	{
		if (option_n(mini->av[1]) == 0)
			print_text(mini, 1);
		else
			print_text(mini, 2);
	}
	else
		printf("\n");
	return (0);
}
