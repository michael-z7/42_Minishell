/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mehmeyil <mehmeyil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/19 22:52:18 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/22 17:49:35 by mehmeyil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	create_env_copy(t_shell *mini, char **envp)
{
	int		i;
	int		size;

	i = 0;
	size = get_env_size(envp);
	mini->env = malloc((size + 1) * sizeof(char *));
	if (!mini->env)
		return (throw_error(mini, MALLOC));
	mini->export_env = malloc((size + 1) * sizeof(char *));
	if (!mini->export_env)
		return (throw_error(mini, MALLOC));
	while (envp[i])
	{
		mini->env[i] = ft_strdup(envp[i]);
		mini->export_env[i] = ft_strdup(envp[i]);
		if (!mini->env[i] || !mini->export_env[i])
			return (throw_error(mini, MALLOC));
		i++;
	}
	mini->env[i] = NULL;
	mini->export_env[i] = NULL;
	return (0);
}

void	sort_export_env(char **env)
{
	int		i;
	char	*temp;
	int		size;

	temp = NULL;
	size = get_env_size(env);
	while (size >= 0)
	{
		i = 0;
		while (i < size - 1)
		{
			if (ft_strcmp(env[i], env[i + 1]) > 0)
			{
				temp = env[i];
				env[i] = env[i + 1];
				env[i + 1] = temp;
			}
			i++;
		}
		size--;
	}
}

int	init_env(t_shell *mini, char **envp)
{
	mini->shlvl = 1;
	if (create_env_copy(mini, envp) == -1)
		return (ft_putstr_fd("Could not create an environment\n", 2), -1);
	sort_export_env(mini->export_env);
	if (shlvl_inc(mini) == -1)
		return (ft_putstr_fd("Could not create an environment\n", 2), -1);
	return (0);
}
