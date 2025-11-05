NAME = minishell
SRCS = main.c process.c utils.c utils2.c utils3.c utils4.c utils5.c signals.c builtins.c \
		builtins/cd.c \
		builtins/cd_utils.c \
		builtins/echo.c \
		builtins/env.c \
		builtins/exit.c \
		builtins/pwd.c \
		builtins/export.c \
		builtins/export_utils.c \
		builtins/unset.c \
		env/env.c \
		env/env_utils.c \
		env/shlvl.c \
		clean_env/get_env_info.c \
		clean_env/create_env.c \
		clean_env/copy_clean_env.c \
		parsing/env_var.c \
		parsing/parse.c \
		parsing/prep_for_conv_and_sep_utils.c \
		parsing/prep_for_conv_and_sep.c \
		parsing/quotes_format.c \
		parsing/tokens.c \
		parsing/validate_sign.c \
		parsing/convert_all.c \
		parsing/convert_all_utils.c \
		parsing/convert_all_utils2.c \
		parsing/convert_all_utils3.c \
		parsing/convert_all_utils4_cdq.c \
		parsing/convert_cases.c \
		parsing/tokens_utils.c \
		parsing/quotes_utils.c \
		parsing/get_commands/extract_commands.c \
		parsing/get_commands/get_num_of_pipes.c \
		executions/multiplepipes.c \
		executions/outs.c \
		executions/ins.c \
		executions/heredoc.c \
		executions/create_av.c \
		executions/heredoc_utils.c \
		executions/execution_order.c \
		executions/pipes.c \
		memory/freeing.c \
		memory/init_struct_vars.c
OBJS = $(SRCS:.c=.o)
CC = cc
CFLAGS = -Wall -Wextra -Werror -I./ -I /usr/local/opt/readline/include
RM = rm -rf

all: $(NAME)

$(NAME): $(OBJS)
		$(MAKE) -C ./libft
		$(CC) $(OBJS) -Llibft -lft -o $(NAME) -lreadline -L /usr/local/opt/readline/lib
clean:
		$(MAKE) clean -C ./libft
		$(RM) $(OBJS)
fclean:	clean
		$(MAKE) fclean -C ./libft
		$(RM) $(NAME)
re:		fclean all

.PHONY: all clean fclean re
