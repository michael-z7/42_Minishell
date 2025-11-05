/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   convert_all_utils3.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtrojano <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/28 21:32:11 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/04 20:51:42 by mtrojano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	has_dollar(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '$')
			return (0);
		i++;
	}
	return (-1);
}

int	between_quotes(char *str)
{
	if (str[0] == '\'' && str[ft_strlen(str) - 1] == '\'')
		return (1);
	else if (str[0] == '"' && str[ft_strlen(str) - 1] == '"')
		return (2);
	return (-1);
}

int	legit_name(char *name)
{
	if (ft_strlen(name) >= 2 && correct_name(name + 1) == 0)
		return (0);
	else if (ft_strlen(name) >= 2 && name[1] == '?')
		return (1);
	return (-1);
}

char	*get_exit_status(t_shell *mini, char *str)
{
	char	*value;
	char	*ex_stat_str;
	char	*rest;

	rest = NULL;
	ex_stat_str = ft_itoa(mini->exit_stat);
	if (!ex_stat_str)
		return (NULL);
	value = NULL;
	value = ft_strjoin_gnl(value, ex_stat_str, -1, 0);
	if (!value)
		return (free(ex_stat_str), NULL);
	if (ft_strlen(str) != 2)
	{
		rest = ft_substr(str, 2, (size_t)(ft_strlen(str) - 2));
		if (!rest)
			return (free(ex_stat_str), free(value), NULL);
		value = ft_strjoin(value, rest);
		if (!value)
			return (free(ex_stat_str), free(rest), NULL);
		free(rest);
	}
	return (free(ex_stat_str), value);
}

char	*join_value(t_shell *mini, char *str, char *new)
{
	char	*value;
	char	*joined;

	if (legit_name(str) == 0)
	{
		value = find_var_extract_val(mini, str + 1, 0, 0);
		if (!value)
			return (NULL);
	}
	else if (legit_name(str) == 1)
	{
		value = get_exit_status(mini, str);
		if (!value)
			return (NULL);
	}
	else
	{
		value = ft_strdup(str);
		if (!value)
			return (NULL);
	}
	joined = ft_strjoin_gnl(new, value, -1, 0);
	if (!joined)
		return (free(value), NULL);
	return (free(value), joined);
}

// char	*join_value(t_shell *mini, char *str, char *new)
// {
// 	char	*value;

// 	if (legit_name(str) == 0)
// 	{
// 		value = find_var_extract_val(mini, str + 1, 0, 0);
// 		if (!value)
// 			return (NULL);
// 	}
// 	else if (legit_name(str) == 1)
// 	{
// 		value = get_exit_status(mini, str);
// 		if (!value)
// 			return (NULL);
// 	}
// 	else
// 	{
// 		value = ft_strdup(str);
// 		if (!value)
// 			return (NULL);
// 	}
// 	new = ft_strjoin_gnl(new, value, -1, 0);
// 	if (!new)
// 		return (free(value), NULL);
// 	return (free(value), new);
// }
