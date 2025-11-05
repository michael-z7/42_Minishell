/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shlvl.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtrojano <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/27 15:21:36 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/03 21:05:34 by mtrojano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	increment(t_shell *mini)
{
	char	*shlvl_str;
	char	*shlvl_var;

	shlvl_var = NULL;
	shlvl_str = ft_itoa((mini->shlvl + 1));
	if (!shlvl_str)
		return (throw_error(mini, MALLOC));
	shlvl_var = ft_strdup("SHLVL=");
	if (!shlvl_var)
		return (free(shlvl_str), throw_error(mini, MALLOC));
	shlvl_var = ft_strjoin_gnl(shlvl_var, shlvl_str, -1, 0);
	if (!shlvl_var)
		return (free(shlvl_str), throw_error(mini, MALLOC));
	if (export(mini, shlvl_var) == -1)
		return (free(shlvl_str), free(shlvl_var), throw_error(mini, MALLOC));
	free(shlvl_str);
	free(shlvl_var);
	mini->shlvl++;
	return (0);
}

int	get_current_shlvl_and_inc(t_shell *mini)
{
	char	*cur_level;

	if (var_exists(mini, "SHLVL") == 0)
	{
		cur_level = find_var_extract_val(mini, "SHLVL", 0, 0);
		if (!cur_level)
			return (throw_error(mini, MALLOC));
		mini->shlvl = ft_atoi(cur_level);
		free(cur_level);
		if (increment(mini) == -1)
			return (throw_error(mini, MALLOC));
	}
	return (0);
}

int	shlvl_inc(t_shell *mini)
{
	char	*shlvl_str;
	char	*shlvl_var;

	shlvl_str = NULL;
	shlvl_var = NULL;
	if (get_current_shlvl_and_inc(mini) == -1)
		return (-1);
	else if (var_exists(mini, "SHLVL") == -1)
	{
		shlvl_str = ft_itoa((mini->shlvl + 1));
		if (!shlvl_str)
			return (throw_error(mini, MALLOC));
		shlvl_var = ft_strdup("SHLVL=");
		if (!shlvl_var)
			return (free(shlvl_str), throw_error(mini, MALLOC));
		shlvl_var = ft_strjoin_gnl(shlvl_var, shlvl_str, -1, 0);
		if (!shlvl_var)
			return (free(shlvl_str), throw_error(mini, MALLOC));
		if (export(mini, shlvl_var) == -1)
			return (free(shlvl_str), free(shlvl_var),
				throw_error(mini, MALLOC));
		free(shlvl_str);
		free(shlvl_var);
	}
	return (mini->shlvl++, 0);
}
