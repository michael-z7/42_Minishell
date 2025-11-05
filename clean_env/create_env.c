/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_env.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtrojano <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/13 18:05:17 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/04 21:14:35 by mtrojano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	assign_values(t_shell *mini, t_clean *clean)
{
	mini->clean_env[1] = ft_strjoin(mini->clean_env[1], clean->user);
	if (!mini->clean_env[1])
		return (throw_error(mini, MALLOC));
	mini->clean_env[2] = ft_strjoin(mini->clean_env[2], clean->path);
	if (!mini->clean_env[2])
		return (throw_error(mini, MALLOC));
	mini->clean_env[3] = ft_strjoin(mini->clean_env[3], clean->home);
	if (!mini->clean_env[3])
		return (throw_error(mini, MALLOC));
	mini->clean_env[4] = ft_strjoin(mini->clean_env[4], clean->oldpwd);
	if (!mini->clean_env[4])
		return (throw_error(mini, MALLOC));
	mini->clean_env[5] = ft_strjoin(mini->clean_env[5], clean->pwd);
	if (!mini->clean_env[5])
		return (throw_error(mini, MALLOC));
	return (0);
}

void	free_clean_struct(t_clean *clean)
{
	if (clean->user)
		free_str(&clean->user);
	if (clean->path)
		free_str(&clean->path);
	if (clean->home)
		free_str(&clean->home);
	if (clean->oldpwd)
		free_str(&clean->oldpwd);
	if (clean->pwd)
		free_str(&clean->pwd);
}

char	*ft_strjoin_gnl(char *s1, char *s2, int pos, int pos2)
{
	char	*temp;

	if (!s1)
	{
		s1 = malloc(1);
		if (!s1)
			return (NULL);
		s1[0] = '\0';
	}
	temp = malloc((ft_strlen(s1) + ft_strlen(s2)) + 1);
	if (!temp)
	{
		if (s1)
			free(s1);
		return (NULL);
	}
	while (s1[++pos])
		temp[pos] = s1[pos];
	while (s2[pos2])
		temp[pos++] = s2[pos2++];
	temp[pos] = '\0';
	return (free(s1), temp);
}

int	init_clean_env(t_shell *mini)
{
	mini->clean_env = malloc(7 * sizeof(char *));
	if (!mini->clean_env)
		return (-1);
	mini->clean_env[0] = ft_strdup("SHLVL=2\0");
	if (!mini->clean_env[0])
		return (-1);
	mini->shlvl = 2;
	mini->clean_env[1] = ft_strdup("USER=\0");
	if (!mini->clean_env[1])
		return (-1);
	mini->clean_env[2] = ft_strdup("PATH=\0");
	if (!mini->clean_env[2])
		return (-1);
	mini->clean_env[3] = ft_strdup("HOME=\0");
	if (!mini->clean_env[3])
		return (-1);
	mini->clean_env[4] = ft_strdup("OLDPWD=\0");
	if (!mini->clean_env[4])
		return (-1);
	mini->clean_env[5] = ft_strdup("PWD=\0");
	if (!mini->clean_env[5])
		return (-1);
	mini->clean_env[6] = NULL;
	return (0);
}

int	create_env(t_shell *mini)
{
	t_clean	clean;

	if (init_clean_env(mini) == -1)
	{
		if (mini->clean_env)
			free_env(&mini->clean_env);
		return (throw_error(mini, MALLOC));
	}
	if (get_env_info(mini, &clean) == -1)
		return (free_clean_struct(&clean), free_env(&mini->clean_env), -1);
	if (assign_values(mini, &clean) == -1)
		return (free_env(&mini->clean_env), free_clean_struct(&clean), -1);
	if (copy_clean_env(mini) == -1)
		return (free_clean_struct(&clean), -1);
	free_clean_struct(&clean);
	return (0);
}
