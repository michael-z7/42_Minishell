/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_var.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtrojano <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/24 15:25:38 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/20 20:06:59 by mtrojano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	locate_var_get_len(t_shell *mini, char *name, int option)
{
	int	i;
	int	x;
	int	len;

	i = 0;
	x = 0;
	while (mini->env[i])
	{
		x = 0;
		len = 0;
		while (mini->env[i][x] != '=' && name[x] && name[x] == mini->env[i][x])
		{
			x++;
			len++;
		}
		if (mini->env[i][x] == '=' && name[x] == '\0' && option == 1)
			return (len);
		if (mini->env[i][x] == '=' && name[x] == '\0' && option == 2)
			return (i);
		i++;
	}
	return (0);
}

char	*find_var_extract_val(t_shell *mini, char *name, int i, int x)
{
	char	*value;
	int		value_len;
	int		start;

	if (name[0] == '$')
		name++;
	start = locate_var_get_len(mini, name, 1);
	if (start == 0)
	{
		value = malloc(1);
		if (!value)
			return (NULL);
		value[0] = '\0';
		return (value);
	}
	i = locate_var_get_len(mini, name, 2);
	value_len = ft_strlen(mini->env[i]) - start - 1;
	value = malloc(value_len + 1);
	if (!value)
		return (NULL);
	start++;
	while (mini->env[i][start])
		value[x++] = mini->env[i][start++];
	value[x] = '\0';
	return (value);
}
