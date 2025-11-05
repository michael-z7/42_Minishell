/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtrojano <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/22 19:04:57 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/02 20:07:54 by mtrojano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	var_exists(t_shell *mini, char *arg_name)
{
	int	i;
	int	var_name_len;
	int	arg_name_len;

	i = 0;
	arg_name_len = get_name_len(arg_name);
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

void	print_sorted_env(char **env, int i, int x)
{
	char	c;
	int		opened;

	c = '"';
	opened = 0;
	while (env[i])
	{
		write(1, "declare -x ", 11);
		opened = 0;
		x = 0;
		while (env[i][x])
		{
			write(1, &env[i][x], 1);
			if (opened == 0 && env[i][x] == '=')
			{
				write(1, &c, 1);
				opened++;
			}
			x++;
		}
		if (opened != 0)
			write(1, &c, 1);
		write(1, "\n", 1);
		i++;
	}
}

int	export(t_shell *mini, char *name)
{
	if (var_exists(mini, name) == 0)
	{
		if (delete_var_export_env(mini, name, 0, 0) == -1)
			return (-1);
		if (update_env(mini) == -1)
			return (-1);
		sort_export_env(mini->export_env);
	}
	if (add_var(mini, name) == -1)
		return (-1);
	return (0);
}
