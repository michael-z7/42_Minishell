/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   extract_commands.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtrojano <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/08 23:00:24 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/09 18:28:07 by mtrojano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	init_commands(t_shell *mini)
{
	int	size;
	int	i;

	i = 0;
	size = num_of_pipes(mini) + 1;
	mini->commands = malloc((size + 1) * sizeof(char **));
	if (!mini->commands)
		return (-1);
	while (i < size)
	{
		mini->commands[i] = malloc(1 * sizeof(char *));
		if (!mini->commands[0])
			return (-1);
		mini->commands[i][0] = NULL;
		i++;
	}
	mini->commands[i] = NULL;
	return (0);
}

void	free_commands(char ****env)
{
	int	i;
	int	x;

	i = 0;
	x = 0;
	if (!*env)
		return ;
	while ((*env)[i])
	{
		x = 0;
		while ((*env)[i][x])
		{
			free((*env)[i][x]);
			x++;
		}
		free((*env)[i]);
		i++;
	}
	free(*env);
	*env = NULL;
}

int	extract_commands(t_shell *mini, int i, int x)
{
	if (init_commands(mini) == -1)
		return (-1);
	while (mini->tokens[i])
	{
		if (get_type(mini, i) == PIPE)
			x++;
		else
		{
			mini->commands[x] = add_to_array(mini->commands[x],
					mini->tokens[i]);
			if (!mini->commands[x])
				return (-1);
		}
		i++;
	}
	return (0);
}
