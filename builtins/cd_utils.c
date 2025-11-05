/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_utils.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtrojano <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/22 21:40:22 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/20 21:06:50 by mtrojano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	update_pwd_oldpwd(t_shell *mini, char *pwd, char *oldpwd)
{
	if (update_oldpwd_env(mini, oldpwd) == -1)
		return (-1);
	if (update_pwd_env(mini, pwd) == -1)
		return (-1);
	if (update_oldpwd_export_env(mini, oldpwd) == -1)
		return (-1);
	if (update_pwd_export_env(mini, pwd) == -1)
		return (-1);
	return (0);
}

int	check_cd_errors(t_shell *mini)
{
	if (get_env_size(mini->av) >= 3)
		return (throw_error_bi(mini, "Too many arguments"));
	else if (mini->av[1] && (mini->av[1][0] == '-' || mini->av[1][0] == '~'))
		return (throw_error_bi(mini, "Only relative or absolute path allowed"));
	return (0);
}

int	change_directory(t_shell *mini, char *pwd, char *oldpwd)
{
	if (find_pwd(mini) == -1)
		return (throw_error(mini, MALLOC));
	oldpwd = ft_strdup(mini->pwd);
	if (!oldpwd)
		return (free_str(&mini->pwd), throw_error(mini, MALLOC));
	if (!mini->av[1])
	{
		if (chdir(getenv("HOME")) != 0)
			return (free_str(&oldpwd),
				free_str(&mini->pwd), perror("cd"), -1);
	}
	else if (chdir(mini->av[1]) != 0)
		return (free_str(&oldpwd), free_str(&mini->pwd),
			cd_error(mini), -1);
	pwd = getcwd(pwd, 0);
	if (!pwd)
		return (free_str(&oldpwd), free_str(&mini->pwd),
			cd_error(mini), -1);
	update_pwd_oldpwd(mini, pwd, oldpwd);
	free(oldpwd);
	return (0);
}

void	just_ret(void)
{
	return ;
}
