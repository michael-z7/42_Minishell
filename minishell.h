/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtrojano <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/18 21:24:59 by mehmeyil          #+#    #+#             */
/*   Updated: 2024/04/23 17:17:59 by mtrojano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# define _DEFAULT_SOURCE
# define _XOPEN_SOURCE 700
# define MALLOC "malloc"
# define PIPE 15
# define GREATER 16
# define SMALLER 17
# define HEREDOC 18
# define APPEND 19
# define STR 20
# define SIMPLE 21
# define COMPLEX 22
# define YES 23
# define NO 24
# define CD 56
# define EXPORT 57
# define UNSET 58
# define EXIT 59
# define PARENT 60
# define CHILD 61
# define HD_CHILD 62

# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <stddef.h>
# include <stdbool.h>
# include <errno.h>
# include <fcntl.h>
# include <errno.h>
# include <string.h>
# include <signal.h>
# include <sys/wait.h>
# include <sys/ioctl.h>
# include <sys/types.h>
# include <readline/history.h>
# include <readline/readline.h>
# include "./libft/libft.h"

extern int	g_signal;

typedef struct s_shell
{
	int			pid;
	int			fd[2];
	int			filein;
	int			fileout;
	char		*paths;
	char		**command_paths;
	char		*full_cmd;
	int			cmd_404;
	char		*command;
	char		**env;
	char		**clean_env;
	char		**export_env;
	char		*input_str;
	char		**tokens;
	char		**conv_tkns;
	int			*valid_sign_id;
	int			*new_valid_id;
	int			error;
	int			exit_stat;
	int			shlvl;
	int			export;
	int			*expanded;
	int			first_added;
	char		**temp;
	char		**temp_cdq;
	char		*new_temp_str;
	char		*pwd;
	char		**av;
	char		***commands;
	char		**ins;
	char		**outs;
	char		**heredoc_final;
	char		**heredoc_tmp;
	char		**heredoc_read;
	int			stdin_check;
	int			stdout_check;
	int			og_stdin;
	int			og_stdout;
	int			pipe_even[2];
	int			pipe_odd[2];
	int			status;
	int			pipe_err;
	int			exit_flag;
	int			*pids;
}	t_shell;

typedef struct s_clean
{
	char	*user;
	char	*shlvl;
	char	*path;
	char	*home;
	char	*oldpwd;
	char	*pwd;
}	t_clean;

// Executions
int		execute_special_command(t_shell *mini);
int		execute_heredoc(t_shell *mini, char *delimiter);
int		expand_in_heredoc(t_shell *mini);
int		create_av(t_shell *mini, int pos);
int		execute_ins(t_shell *mini, int place);
int		execute_outs(t_shell *mini, int place);
int		prepare(t_shell *mini, int pos);
int		prepare_pipes_for_middle(t_shell *mini, int pos);
int		prepare_pipes_for_last(t_shell *mini, int pos);
void	first(t_shell *mini);
void	middle(t_shell *mini, int pos);
void	last(t_shell *mini, int pos);

//Util Functions
int		throw_error(t_shell *mini, char *err);
int		check_error(t_shell *mini);
int		execute_builtin(t_shell *mini);
void	execute_command(t_shell *mini);
int		throw_error_bi(t_shell *mini, char *err);
int		check_and_get_command(t_shell *mini);
int		init_pids(t_shell *mini);
void	another_av_check(t_shell *mini, int pos);
int		check_dots(t_shell *mini);
void	check_format_and_print_msg(t_shell *mini);

// Utils2 Functions
int		get_type(t_shell *mini, int index);
int		get_type_cmd(t_shell *mini, int pos, int i);
int		get_type_ins_outs(t_shell *mini, int k, int option);
void	reset_stdinout(t_shell *mini);
void	export_error(t_shell *mini, int i);
void	exit_error(t_shell *mini, int i);
void	exit_heredoc(char *str);
void	cd_error(t_shell *mini);

// Path Functions
char	*path_find(char **envp);
int		get_command(t_shell *mini, int i);

//Execute Functions
int		pipeline(t_shell *mini, int pos);

//Signal Functions
int		check_signals_and_exit(t_shell *mini);
void	handle_signal(int sig);
void	handle_sigint_heredoc(int sig);

// Builtins
int		is_builtin(char *str);
int		execute_builtins(t_shell *mini);
int		execute_cd(t_shell *mini);
int		execute_echo(t_shell *mini);
int		execute_env(t_shell *mini);
int		execute_exit(t_shell *mini);
int		execute_pwd(t_shell *mini);
int		execute_export(t_shell *mini);
int		execute_unset(t_shell *mini);

//	cd.c
int		update_pwd_export_env(t_shell *mini, char *pwd);
int		update_oldpwd_export_env(t_shell *mini, char *old);
int		update_pwd_env(t_shell *mini, char *pwd);
int		update_oldpwd_env(t_shell *mini, char *oldpwd);

//	cd_utils.c
int		update_pwd_oldpwd(t_shell *mini, char *pwd, char *oldpwd);
int		change_directory(t_shell *mini, char *pwd, char *oldpwd);
int		check_cd_errors(t_shell *mini);
void	just_ret(void);

//	pwd.c
int		find_pwd(t_shell *mini);
int		check_options(char *str);

//	export.c
int		add_var(t_shell *mini, char *var);
int		correct_name(char *name);

//	export_utils.c
void	print_sorted_env(char **env, int i, int x);
int		var_exists(t_shell *mini, char *arg_name);
int		export(t_shell *mini, char *name);

// Create Clean Env
int		create_env(t_shell *mini);
int		get_env_info(t_shell *mini, t_clean *clean);
int		copy_clean_env(t_shell *mini);
char	*ft_strjoin_gnl(char *s1, char *s2, int pos, int pos2);
void	free_clean_struct(t_clean *clean);

// Environmnet
int		init_env(t_shell *mini, char **envp);
void	sort_export_env(char **env);
int		get_env_size(char **env);
void	free_env(char ***env);
int		update_env(t_shell *mini);
int		valid_var_name(t_shell *mini, char *arg_name);
int		delete_var_export_env(t_shell *mini, char *name, int i, int x);
int		ft_strcmp(char *s1, char *s2);
int		get_env_size(char **env);
int		get_name_len(char *name);
int		shlvl_inc(t_shell *mini);

//Parsing
int		parse_all(t_shell *mini);
int		check_case(t_shell *mini, int i);
int		case_three(t_shell *mini, int i);
//	tokens.c
int		create_tokens(t_shell *mini);
char	**add_to_array(char **arr, char *str);
int		get_end(char *str, int end);
//	tokens_utils.c
int		init_tokens(t_shell *mini);
int		is_sign(char *str, int pos);
int		check_if_double_sign(char *str, int pos);
int		check_if_closed(char *str, int i);

//	validate_sign.c
int		validate_sign(t_shell *mini);
int		*add_id(int *arr, int id);
int		check_if_valid(t_shell *mini, int index);
int		contains_sign(char *str);
//	convert_all.c
int		convert_all(t_shell *mini);
int		extract_convert_and_add(t_shell *mini, int i);
//	convert_all_utils.c
int		init_mini_temp(t_shell *mini);
int		do_else(t_shell *mini, int i);
int		convert_split_add(t_shell *mini, char *str, int i);
//	convert_all_utils2.c
int		get_cur_ix(char **arr);
int		join_whole(t_shell *mini, char *str, int i);
int		split_by_space(t_shell *mini, char *str, int i);
int		update_valid_sign_id(t_shell *mini);
int		only_space(char *str);
//	convert_all_utils3.c
int		has_dollar(char *str);
int		between_quotes(char *str);
int		legit_name(char *name);
char	*join_value(t_shell *mini, char *str, char *new);
char	*get_var_value(t_shell *mini, char *str, int pos);
//	convert_all_utils4_cdq.c
int		extract_from_cdq(t_shell *mini, int i);
//	convert_cases.c
int		no_quotes(t_shell *mini, int i);
int		double_quotes(t_shell *mini, int i);
//	prep_for_conv_and_sep.c
int		prepare_for_var_convert_and_sep(t_shell *mini, int i);
//	prep_for_conv_and_sep_utils.c
int		unclosed_q(char *str, int pos);
//	env_var.c
int		locate_var_get_len(t_shell *mini, char *name, int option);
char	*find_var_extract_val(t_shell *mini, char *name, int i, int x);
//	quotes_format.c
char	*get_rid_of_quotes(char *token);
//	quotes_utils.c
int		has_quotes(char *str);
int		move_to_the_end_of_quote(char *str, int pos);
int		len_to_cut(int *index);
//	./memory
void	free_str(char **str);
void	free_int(int **nums);
void	free_for_next_iter(t_shell *mini);
void	free_all(t_shell *mini);
void	free_all_for_child(t_shell *mini);
void	initialize_struct_variables(t_shell *mini);
//	./parsing/get_commands
int		num_of_pipes(t_shell *mini);
int		extract_commands(t_shell *mini, int i, int x);
void	free_commands(char ****env);

#endif
