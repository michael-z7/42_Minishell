/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mehmeyil <mehmeyil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/06 22:56:24 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/15 23:00:36 by mehmeyil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	update_oldpwd_env(t_shell *mini, char *oldpwd)
{
	int	i;

	i = 0;
	while (mini->env[i])
	{
		if (ft_strncmp(mini->env[i], "OLDPWD=", 7) == 0)
		{
			free_str(&mini->env[i]);
			mini->env[i] = ft_strdup("OLDPWD=");
			if (!mini->env[i])
				return (throw_error(mini, MALLOC));
			mini->env[i] = ft_strjoin_gnl(mini->env[i], oldpwd, -1, 0);
			if (!mini->env[i])
				return (throw_error(mini, MALLOC));
		}
		i++;
	}
	return (0);
}

int	update_pwd_env(t_shell *mini, char *pwd)
{
	int	i;

	i = 0;
	while (mini->env[i])
	{
		if (ft_strncmp(mini->env[i], "PWD=", 4) == 0)
		{
			free_str(&mini->env[i]);
			mini->env[i] = ft_strdup("PWD=");
			if (!mini->env[i])
				return (throw_error(mini, MALLOC));
			mini->env[i] = ft_strjoin_gnl(mini->env[i], pwd, -1, 0);
			if (!mini->env[i])
				return (throw_error(mini, MALLOC));
		}
		i++;
	}
	return (0);
}

int	update_oldpwd_export_env(t_shell *mini, char *old)
{
	int	i;

	i = 0;
	while (mini->export_env[i])
	{
		if (ft_strncmp(mini->export_env[i], "OLDPWD=", 7) == 0)
		{
			free_str(&mini->export_env[i]);
			mini->export_env[i] = ft_strdup("OLDPWD=");
			if (!mini->export_env[i])
				return (throw_error(mini, MALLOC));
			mini->export_env[i] = ft_strjoin_gnl(mini->export_env[i],
					old, -1, 0);
			if (!mini->export_env[i])
				return (throw_error(mini, MALLOC));
		}
		i++;
	}
	return (0);
}

int	update_pwd_export_env(t_shell *mini, char *pwd)
{
	int	i;

	i = 0;
	while (mini->export_env[i])
	{
		if (ft_strncmp(mini->export_env[i], "PWD=", 4) == 0)
		{
			free_str(&mini->export_env[i]);
			mini->export_env[i] = ft_strdup("PWD=");
			if (!mini->export_env[i])
				return (throw_error(mini, MALLOC));
			mini->export_env[i] = ft_strjoin_gnl(mini->export_env[i],
					pwd, -1, 0);
			if (!mini->export_env[i])
				return (throw_error(mini, MALLOC));
		}
		i++;
	}
	return (0);
}

int	execute_cd(t_shell *mini)
{
	char	*oldpwd;
	char	*pwd;

	oldpwd = NULL;
	pwd = NULL;
	mini->pwd = NULL;
	if (check_cd_errors(mini) == -1)
		return (-1);
	else if (change_directory(mini, pwd, oldpwd) == -1)
		return (-1);
	free(pwd);
	free(oldpwd);
	free_str(&mini->pwd);
	return (0);
}
