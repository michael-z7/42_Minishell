/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mehmeyil <mehmeyil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/09 21:24:09 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/22 17:47:08 by mehmeyil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	get_name_len(char *name)
{
	int	len;

	len = 0;
	while (name[len] != '=' && name[len] != '\0')
		len++;
	return (len);
}

int	valid_var_name(t_shell *mini, char *arg_name)
{
	int	i;
	int	var_name_len;
	int	arg_name_len;

	i = 0;
	arg_name_len = ft_strlen(arg_name);
	while (mini->env[i])
	{
		var_name_len = get_name_len(mini->env[i]);
		if (arg_name_len == var_name_len)
			if (ft_strncmp(mini->env[i], arg_name, var_name_len) == 0)
				return (0);
		i++;
	}
	return (-1);
}

int	delete_var_export_env(t_shell *mini, char *name, int i, int x)
{
	int	size;
	int	name_len;

	name_len = get_name_len(name);
	size = get_env_size(mini->export_env);
	free_env(&mini->export_env);
	mini->export_env = malloc((size) * sizeof(char *));
	if (!mini->export_env)
		return (throw_error(mini, MALLOC));
	while (mini->env[i])
	{
		if (ft_strncmp(mini->env[i], name, name_len) == 0)
			i++;
		else
		{
			mini->export_env[x] = ft_strdup(mini->env[i]);
			if (!mini->export_env[x])
				return (free_env(&mini->export_env), throw_error(mini, MALLOC));
			x++;
			i++;
		}
	}
	mini->export_env[x] = NULL;
	return (0);
}

int	update_env(t_shell *mini)
{
	int		i;
	int		size;

	i = 0;
	size = get_env_size(mini->export_env);
	free_env(&mini->env);
	mini->env = malloc((size + 1) * sizeof(char *));
	if (!mini->env)
		return (throw_error(mini, MALLOC));
	while (mini->export_env[i])
	{
		mini->env[i] = ft_strdup(mini->export_env[i]);
		if (!mini->env[i])
			return (free_env(&mini->env), throw_error(mini, MALLOC));
		i++;
	}
	mini->env[i] = NULL;
	return (0);
}

int	execute_unset(t_shell *mini)
{
	int	i;

	i = 1;
	if (!mini->av[i])
		return (0);
	if (check_options(mini->av[i]) == -1)
		return (ft_putstr_fd("Options not allowed\n", 2), 0);
	while (mini->av[i])
	{
		if (valid_var_name(mini, mini->av[i]) == 0)
		{
			if (delete_var_export_env(mini, mini->av[i], 0, 0) == -1)
				return (-1);
			if (update_env(mini) == -1)
				return (-1);
			sort_export_env(mini->export_env);
		}
		i++;
	}
	return (0);
}
