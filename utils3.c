/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils3.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtrojano <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/15 23:08:51 by mehmeyil          #+#    #+#             */
/*   Updated: 2024/04/22 20:07:53 by mtrojano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./minishell.h"

void	export_error(t_shell *mini, int i)
{
	write(2, "export: \'", 9);
	write(2, mini->av[i], ft_strlen(mini->av[i]));
	write(2, "\': not a valid identifier\n", 27);
	mini->exit_stat = 1;
	mini->error = 1;
}

void	exit_error(t_shell *mini, int i)
{
	write(2, "exit\nexit: ", 12);
	write(2, mini->av[i], ft_strlen(mini->av[i]));
	write(2, ": numeric argument required\n", 29);
	mini->exit_stat = 1;
	mini->error = 1;
}

void	exit_heredoc(char *str)
{
	write(2, "warning: here-document delimited"
		" by end-of-file (wanted \'", 57);
	write(2, str, ft_strlen(str));
	write(2, "\')\n", 4);
}

void	cd_error(t_shell *mini)
{
	write(2, "cd: ", 5);
	write(2, mini->av[1], ft_strlen(mini->av[1]));
	write(2, ": No such file or directory\n", 29);
	mini->exit_stat = 1;
}

int	check_and_get_command(t_shell *mini)
{
	if (get_command(mini, -1) == -1)
	{
		if (mini->cmd_404 == YES)
			check_format_and_print_msg(mini);
		else
			return (throw_error(mini, MALLOC));
	}
	return (0);
}
