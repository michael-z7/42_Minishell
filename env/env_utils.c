/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mehmeyil <mehmeyil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/22 18:47:13 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/15 21:04:48 by mehmeyil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	free_env(char ***env)
{
	int	i;

	i = 0;
	if (!*env)
		return ;
	while ((*env)[i])
	{
		free((*env)[i]);
		i++;
	}
	free(*env);
	*env = NULL;
}

int	get_env_size(char **env)
{
	int	size;

	size = 0;
	while (env[size])
		size++;
	return (size);
}

int	ft_strcmp(char *s1, char *s2)
{
	if (!s1 || !s2)
		return (-1);
	while (*s1 != '\0' || *s2 != '\0')
	{
		if ((unsigned char)*s1 - (unsigned char)*s2 < 0)
			return (-1);
		if ((unsigned char)*s1 - (unsigned char)*s2 > 0)
			return (1);
		s1++;
		s2++;
	}
	return (0);
}
