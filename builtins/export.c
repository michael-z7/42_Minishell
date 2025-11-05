/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mehmeyil <mehmeyil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/09 21:21:10 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/22 17:45:51 by mehmeyil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	add_var_to_export_env(t_shell *mini, char *var)
{
	int		i;
	int		size;

	i = 0;
	size = get_env_size(mini->env);
	free_env(&mini->export_env);
	mini->export_env = malloc((size + 2) * sizeof(char *));
	if (!mini->export_env)
		return (-1);
	while (mini->env[i])
	{
		mini->export_env[i] = ft_strdup(mini->env[i]);
		if (!mini->export_env[i])
			return (-1);
		i++;
	}
	mini->export_env[i] = ft_strdup(var);
	if (!mini->export_env[i])
		return (-1);
	mini->export_env[i + 1] = NULL;
	return (0);
}

int	add_var_to_env(t_shell *mini)
{
	int		i;
	int		size;

	i = 0;
	size = get_env_size(mini->export_env);
	free_env(&mini->env);
	mini->env = malloc((size + 1) * sizeof(char *));
	if (!mini->env)
		return (-1);
	while (mini->export_env[i])
	{
		mini->env[i] = ft_strdup(mini->export_env[i]);
		if (!mini->env[i])
			return (free_env(&mini->env), -1);
		i++;
	}
	mini->env[i] = NULL;
	return (0);
}

int	add_var(t_shell *mini, char *var)
{
	if (add_var_to_export_env(mini, var) == -1)
		return (throw_error(mini, MALLOC));
	if (add_var_to_env(mini) == -1)
		return (throw_error(mini, MALLOC));
	sort_export_env(mini->export_env);
	return (0);
}

int	correct_name(char *name)
{
	int	i;

	i = 0;
	if ((name[0] >= '0' && name[0] <= '9') || name[0] == '=')
		return (-1);
	while (name[i] && name[i] != '=')
	{
		if (name[i] == '_' || ft_isalnum(name[i]) == 1)
			i++;
		else
			return (-1);
	}
	return (0);
}

int	execute_export(t_shell *mini)
{
	int	i;

	i = 1;
	if (!mini->av[i])
		return (print_sorted_env(mini->export_env, 0, 0), 0);
	if (check_options(mini->av[i]) == -1)
		return (ft_putstr_fd("No options allowed\n", 2), 0);
	while (mini->av[i])
	{
		if (correct_name(mini->av[i]) == 0)
		{
			if (export(mini, mini->av[i]) == -1)
				return (-1);
		}
		else
			export_error(mini, i);
		i++;
	}
	return (0);
}
