/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mehmeyil <mehmeyil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/06 22:56:47 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/22 17:46:20 by mehmeyil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	check_options(char *str)
{
	if (str && str[0] == '-')
		return (-1);
	return (0);
}

int	find_pwd(t_shell *mini)
{
	int	i;

	i = 0;
	while (mini->env[i])
	{
		if (ft_strncmp(mini->env[i], "PWD=", 4) == 0)
		{
			mini->pwd = find_var_extract_val(mini, "PWD", 0, 0);
			if (!mini->pwd)
				return (throw_error(mini, MALLOC));
		}
		i++;
	}
	return (0);
}

int	execute_pwd(t_shell *mini)
{
	mini->pwd = NULL;
	if (mini->av[1])
		if (check_options(mini->av[1]) == -1)
			return (ft_putstr_fd("No options allowed\n", 2), 0);
	if (find_pwd(mini) == -1)
		return (-1);
	if (!mini->pwd)
		mini->pwd = getcwd(mini->pwd, 0);
	printf("%s\n", mini->pwd);
	free_str(&mini->pwd);
	return (0);
}
