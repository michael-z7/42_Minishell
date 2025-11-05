/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_struct_vars.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtrojano <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/03 18:17:12 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/20 20:08:37 by mtrojano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	init_part2(t_shell *mini)
{
	mini->heredoc_read = NULL;
	mini->heredoc_tmp = NULL;
	mini->heredoc_final = NULL;
	mini->error = 0;
	mini->filein = 0;
	mini->fileout = 0;
	mini->cmd_404 = 0;
	mini->export = 0;
	mini->stdin_check = 0;
	mini->stdout_check = 0;
	mini->og_stdout = 0;
	mini->og_stdin = 0;
	mini->pipe_err = 0;
	mini->exit_flag = 0;
	mini->pids = NULL;
}

void	initialize_struct_variables(t_shell *mini)
{
	mini->paths = NULL;
	mini->command_paths = NULL;
	mini->full_cmd = NULL;
	mini->command = NULL;
	mini->env = NULL;
	mini->clean_env = NULL;
	mini->export_env = NULL;
	mini->input_str = NULL;
	mini->tokens = NULL;
	mini->conv_tkns = NULL;
	mini->valid_sign_id = NULL;
	mini->new_valid_id = NULL;
	mini->expanded = NULL;
	mini->temp = NULL;
	mini->temp_cdq = NULL;
	mini->new_temp_str = NULL;
	mini->pwd = NULL;
	mini->exit_stat = 0;
	mini->av = NULL;
	mini->commands = NULL;
	mini->ins = NULL;
	mini->outs = NULL;
	init_part2(mini);
}
