/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_num_of_pipes.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtrojano <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/09 17:55:57 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/09 17:57:58 by mtrojano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	num_of_pipes(t_shell *mini)
{
	int	i;
	int	num;

	i = 0;
	num = 0;
	while (mini->tokens[i])
	{
		if (get_type(mini, i) == PIPE)
			num++;
		i++;
	}
	return (num);
}
