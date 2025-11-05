/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtrojano <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/21 14:07:02 by mehmeyil          #+#    #+#             */
/*   Updated: 2024/04/23 17:55:24 by mtrojano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	free_heredoc(t_shell *mini)
{
	free_env(&mini->heredoc_final);
	free_env(&mini->heredoc_read);
	free_env(&mini->heredoc_tmp);
}

int	init_heredoc(t_shell *mini)
{
	mini->heredoc_read = malloc(1 * sizeof(char *));
	if (!mini->heredoc_read)
		return (-1);
	mini->heredoc_read[0] = NULL;
	mini->heredoc_tmp = malloc(1 * sizeof(char *));
	if (!mini->heredoc_tmp)
		return (-1);
	mini->heredoc_tmp[0] = NULL;
	mini->heredoc_final = malloc(1 * sizeof(char *));
	if (!mini->heredoc_final)
		return (-1);
	mini->heredoc_final[0] = NULL;
	return (0);
}

int	read_from_input(t_shell *mini, char *delimiter)
{
	char	*line;

	line = NULL;
	while (1)
	{
		line = readline("> ");
		if (g_signal == SIGINT)
			break ;
		if (!line)
		{
			exit_heredoc(delimiter);
			break ;
		}
		if (ft_strcmp(line, delimiter) == 0)
			break ;
		mini->heredoc_read = add_to_array(mini->heredoc_read, line);
		if (!mini->heredoc_read)
			return (throw_error(mini, MALLOC), -1);
		free(line);
	}
	return (0);
}

int	write_to_temp_file(t_shell *mini)
{
	int	fl;
	int	i;

	i = 0;
	fl = open("temp.txt", O_TRUNC | O_CREAT | O_WRONLY, 0644);
	if (fl == -1)
		return (throw_error(mini, "open"), -1);
	while (mini->heredoc_final[i])
	{
		if (write(fl, mini->heredoc_final[i],
				ft_strlen(mini->heredoc_final[i])) == -1)
			return (-1);
		if (write(fl, "\n", 1) == -1)
			return (-1);
		i++;
	}
	close(fl);
	return (0);
}

int	execute_heredoc(t_shell *mini, char *delimiter)
{
	int	file;

	signal(SIGQUIT, SIG_IGN);
	signal(SIGINT, handle_sigint_heredoc);
	if (init_heredoc(mini) == -1)
		return (free_heredoc(mini), throw_error(mini, MALLOC));
	if (read_from_input(mini, delimiter) == -1)
		return (free_heredoc(mini), -1);
	if (g_signal == SIGINT)
	{
		free_heredoc(mini);
		free_all(mini);
		exit(130);
	}
	if (expand_in_heredoc(mini) == -1)
		return (free_heredoc(mini), -1);
	if (write_to_temp_file(mini) == -1)
		return (free_heredoc(mini), -1);
	file = open("temp.txt", O_RDONLY);
	if (file == -1)
		return (free_heredoc(mini), throw_error(mini, "open"));
	free_heredoc(mini);
	return (file);
}
