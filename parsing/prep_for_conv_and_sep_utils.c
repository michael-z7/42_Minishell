/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prep_for_conv_and_sep_utils.c                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtrojano <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/19 19:51:40 by mtrojano          #+#    #+#             */
/*   Updated: 2024/03/19 19:53:14 by mtrojano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	unclosed_q(char *str, int pos)
{
	if (str[pos] == '"' && check_if_closed(str, pos) == 0)
		return (-1);
	if (str[pos] == '\'' && check_if_closed(str, pos) == 0)
		return (-1);
	return (0);
}
