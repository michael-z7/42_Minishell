/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   freeing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtrojano <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/02 18:22:33 by mtrojano          #+#    #+#             */
/*   Updated: 2024/04/18 18:57:54 by mtrojano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	free_str(char **str)
{
	if (!*str)
		return ;
	free(*str);
	*str = NULL;
}

void	free_int(int **nums)
{
	if (!*nums)
		return ;
	free(*nums);
	*nums = NULL;
}

void	free_for_next_iter(t_shell *mini)
{
	free_int(&mini->valid_sign_id);
	free_env(&mini->tokens);
	free_env(&mini->temp);
	free_env(&mini->conv_tkns);
	free_int(&mini->new_valid_id);
	free_env(&mini->temp_cdq);
	free_str(&mini->new_temp_str);
	free_int(&mini->expanded);
	free_env(&mini->command_paths);
	free_str(&mini->input_str);
	free_commands(&mini->commands);
	free_env(&mini->ins);
	free_env(&mini->outs);
	free_env(&mini->av);
	free_int(&mini->pids);
}

void	free_all(t_shell *mini)
{
	free_for_next_iter(mini);
	free_str(&mini->command);
	free_str(&mini->full_cmd);
	free_env(&mini->env);
	free_env(&mini->export_env);
	free_env(&mini->clean_env);
	free_str(&mini->pwd);
}

void	free_all_for_child(t_shell *mini)
{
	free_int(&mini->valid_sign_id);
	free_env(&mini->tokens);
	free_env(&mini->temp);
	free_env(&mini->conv_tkns);
	free_int(&mini->new_valid_id);
	free_env(&mini->temp_cdq);
	free_str(&mini->new_temp_str);
	free_int(&mini->expanded);
	free_env(&mini->command_paths);
	free_str(&mini->input_str);
	free_commands(&mini->commands);
	free_env(&mini->ins);
	free_env(&mini->outs);
	free_str(&mini->command);
	free_env(&mini->export_env);
	free_env(&mini->clean_env);
	free_str(&mini->pwd);
	free_int(&mini->pids);
}
