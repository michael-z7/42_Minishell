/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_env_info.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtrojano <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/13 21:34:18 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/04 21:16:34 by mtrojano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	get_directory(t_clean *clean)
{
	char	*directory;

	directory = NULL;
	clean->oldpwd = NULL;
	clean->pwd = NULL;
	directory = getcwd(directory, 0);
	if (!directory)
		return (-1);
	clean->oldpwd = ft_strjoin_gnl(clean->oldpwd, directory, -1, 0);
	if (!clean->oldpwd)
		return (free(directory), -1);
	clean->pwd = ft_strjoin_gnl(clean->pwd, directory, -1, 0);
	if (!clean->pwd)
		return (free(directory), -1);
	free(directory);
	return (0);
}

int	get_username(t_clean *clean)
{
	clean->user = NULL;
	if (chdir("/home/mehmeyil") != 0)
	{
		clean->user = ft_strjoin_gnl(clean->user, "mtrojano", -1, 0);
		if (!clean->user)
			return (-1);
		return (0);
	}
	clean->user = ft_strjoin_gnl(clean->user, "mehmeyil", -1, 0);
	if (!clean->user)
		return (-1);
	if (chdir(clean->pwd) != 0)
		return (-1);
	return (0);
}

// int	get_username(t_clean *clean, int i, int slash, int pos)
// {
// 	char	username[100];

// 	clean->USER = NULL;
// 	while (clean->PWD[i])
// 	{
// 		if (slash == 3)
// 		{
// 			while (clean->PWD && clean->PWD[i] != '/')
// 			{
// 				username[pos] = clean->PWD[i];
// 				i++;
// 				pos++;
// 			}
// 		}
// 		if (clean->PWD[i] == '/')
// 			slash++;
// 		i++;
// 	}
// 	username[pos] = '\0';
// 	clean->USER = ft_strjoin_gnl(clean->USER, username);
// 	if (!clean->USER)
// 		return (-1);
// 	return (0);
// }

int	create_home(t_clean *clean)
{
	clean->home = NULL;
	clean->home = ft_strjoin_gnl(clean->home, "/home/\0", -1, 0);
	if (!clean->home)
		return (-1);
	clean->home = ft_strjoin_gnl(clean->home, clean->user, -1, 0);
	if (!clean->home)
		return (-1);
	return (0);
}

int	create_path(t_clean *clean)
{
	clean->path = NULL;
	if (ft_strncmp(clean->user, "mtrojano", 8) == 0)
	{
		clean->path = ft_strjoin_gnl(clean->path,
				"/home/mtrojano/bin:/usr/local/sbin:/usr/local/bin:"
				"/usr/sbin:/usr/bin:/sbin:/bin:/usr/games:"
				"/usr/local/games:/snap/bin", -1, 0);
		if (!clean->path)
			return (-1);
	}
	else
	{
		clean->path = ft_strjoin_gnl(clean->path,
				"/home/mehmeyil/bin:/usr/local/sbin:/usr/local/bin:"
				"/usr/sbin:/usr/bin:/sbin:/bin:/usr/games:"
				"/usr/local/games:/snap/bin", -1, 0);
		if (!clean->path)
			return (-1);
	}
	return (0);
}

int	get_env_info(t_shell *mini, t_clean *clean)
{
	if (get_directory(clean) == -1)
		return (throw_error(mini, MALLOC));
	if (get_username(clean) == -1)
		return (throw_error(mini, MALLOC));
	if (create_home(clean) == -1)
		return (throw_error(mini, MALLOC));
	if (create_path(clean) == -1)
		return (throw_error(mini, MALLOC));
	return (0);
}
