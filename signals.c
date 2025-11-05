/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtrojano <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/31 06:17:01 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/23 18:25:51 by mtrojano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	check_signals_and_exit(t_shell *mini)
{
	if (WIFEXITED(mini->status))
		mini->exit_stat = WEXITSTATUS(mini->status);
	else if (WIFSIGNALED(mini->status))
		mini->exit_stat = WTERMSIG(mini->status) + 128;
	if (mini->exit_stat == 131)
		ft_putstr_fd("Quit (core dumped)\n", 2);
	if (mini->exit_stat == 130 && g_signal != SIGINT)
		printf("\n");
	return (0);
}

void	handle_signal(int sig)
{
	if (sig == SIGINT)
	{
		rl_replace_line("", 0);
		rl_on_new_line();
		write(1, "\n", 1);
		rl_redisplay();
	}
}

void	handle_sigint_heredoc(int sig)
{
	if (sig == SIGINT)
	{
		ioctl(0, TIOCSTI, "\n");
		g_signal = SIGINT;
		rl_replace_line("", 0);
		rl_on_new_line();
	}
}
