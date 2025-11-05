/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_av.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtrojano <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/10 18:14:44 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/12 18:12:36 by mtrojano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	init_av(t_shell *mini)
{
	free_env(&mini->av);
	mini->av = malloc(1 * sizeof(char *));
	if (!mini->av)
		return (-1);
	mini->av[0] = NULL;
	return (0);
}

int	init_in_out(t_shell *mini)
{
	free_env(&mini->ins);
	mini->ins = malloc(1 * sizeof(char *));
	if (!mini->ins)
		return (-1);
	mini->ins[0] = NULL;
	free_env(&mini->outs);
	mini->outs = malloc(1 * sizeof(char *));
	if (!mini->outs)
		return (-1);
	mini->outs[0] = NULL;
	return (0);
}

int	check_type_and_add(t_shell *mini, int pos, int i)
{
	if (get_type_cmd(mini, pos, i) == SMALLER
		|| get_type_cmd(mini, pos, i) == HEREDOC)
	{
		mini->ins = add_to_array(mini->ins, mini->commands[pos][i]);
		if (!mini->ins)
			return (-1);
		mini->ins = add_to_array(mini->ins, mini->commands[pos][i + 1]);
		if (!mini->ins)
			return (-1);
	}
	else
	{
		mini->outs = add_to_array(mini->outs, mini->commands[pos][i]);
		if (!mini->outs)
			return (-1);
		mini->outs = add_to_array(mini->outs, mini->commands[pos][i + 1]);
		if (!mini->outs)
			return (-1);
	}
	return (0);
}

int	create_av(t_shell *mini, int pos)
{
	int	i;

	i = 0;
	if (init_av(mini) == -1)
		return (-1);
	if (init_in_out(mini) == -1)
		return (-1);
	while (mini->commands[pos][i])
	{
		if (get_type_cmd(mini, pos, i) != STR)
		{
			if (check_type_and_add(mini, pos, i) == -1)
				return (-1);
			i++;
		}
		else
		{
			mini->av = add_to_array(mini->av, mini->commands[pos][i]);
			if (!mini->av)
				return (-1);
		}
		i++;
	}
	return (0);
}
