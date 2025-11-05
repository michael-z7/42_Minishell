/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtrojano <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/18 21:26:11 by mehmeyil          #+#    #+#             */
/*   Updated: 2024/04/23 17:18:27 by mtrojano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_signal = 0;

char	*path_find(char **envp)
{
	int	m;
	int	i;

	i = 0;
	m = 0;
	while (envp[i])
	{
		if (ft_strncmp(envp[i], "PATH", 4) == 0)
			m = 1;
		i++;
	}
	if (m == 0)
		return (NULL);
	while (ft_strncmp("PATH", *envp, 4))
		envp++;
	return (*envp + 5);
}

int	assign_paths(t_shell *mini)
{
	mini->paths = path_find(mini->env);
	if (mini->paths)
	{
		mini->command_paths = ft_split(mini->paths, ':');
		if (!mini->command_paths)
			return (throw_error(mini, MALLOC), -1);
	}
	mini->input_str = readline("minishell> ");
	if (!mini->input_str)
	{
		write(1, "exit\n", 5);
		free_all(mini);
		exit(mini->exit_stat);
	}
	return (0);
}

void	start_mini(t_shell *mini)
{
	while (1)
	{
		signal(SIGQUIT, SIG_IGN);
		signal(SIGINT, handle_signal);
		if (assign_paths(mini) == -1)
			break ;
		if (mini->input_str[0] != '\0')
		{
			signal(SIGINT, SIG_IGN);
			add_history(mini->input_str);
			if (parse_all(mini) == -1)
				break ;
			if (mini->tokens[0] != NULL)
			{
				if (execute_special_command(mini) == -1)
					break ;
			}
		}
		free_for_next_iter(mini);
	}
}

int	initialize_environment(t_shell *mini, char **envp)
{
	if (!envp[0])
	{
		if (create_env(mini) == -1)
			return (-1);
	}
	else if (init_env(mini, envp) == -1)
		return (-1);
	return (0);
}

int	main(int ac, char **av, char **envp)
{
	t_shell	mini;

	(void)ac;
	(void)av;
	initialize_struct_variables(&mini);
	while (1)
	{
		if (initialize_environment(&mini, envp) != -1)
			start_mini(&mini);
		free_all(&mini);
	}
	return (0);
}
