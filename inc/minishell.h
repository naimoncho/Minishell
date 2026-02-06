/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncheniou <ncheniou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 12:13:31 by ncheniou          #+#    #+#             */
/*   Updated: 2025/12/15 14:35:23 by ncheniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

// personal libs
# include "libft/inc/libft.h"
// global libs
# include <ctype.h>
# include <dirent.h>
# include <errno.h>
# include <fcntl.h>
# include <libgen.h>
# include <limits.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/ioctl.h>
# include <sys/stat.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <termios.h>
# include <unistd.h>

# ifndef PATH_MAX
#  define PATH_MAX 4096
# endif

extern int			g_signal;

typedef enum e_token
{
	T_GENERAL,
	T_CMD,
	T_PIPE,// | pipe
	T_REDIR_IN,// < REDIR_IN
	T_INFILE,// infile
	T_HEREDOC,// << HEREDOC
	T_LIMITER,// (str) para terminar de introducir datos
	T_REDIR_OUT,// > REDIR_OUT
	T_OUTFILE,// outfile
	T_APPEND,
	T_SIZE
}					t_token;

typedef enum e_signal
{
	S_BASE,// señal Base
	S_HEREDOC,// entra en el heredoc
	S_HEREDOC_END,// finalización del heredoc
	S_SIGINT,// Ctrl + C
	S_SIGINT_CMD,// Ctrl + C en medio de una comando
	S_CMD,// se ejecuta un comando
	S_CANCEL_EXEC,// Ctrl + D en heredoc
	S_SIZE
}					t_signal;

typedef struct s_env
{
	struct s_env	*next;
	char			*var_name;
	char			*var_value;
}					t_env;

typedef struct s_parser
{
	char			*cmd;
	char			**new_cmd;
	int				red_in;
	int				red_out;
	struct s_parser	*next;
}					t_parser;

typedef struct s_lexer
{
	int				index;
	char			*data;
	int				type;
	int				in_single_quotes;
	int				in_double_quotes;
	struct s_lexer	*next;
}					t_lexer;

typedef struct s_shell
{
	char			**paths;
	char			**cmd_args;
	int				cmd_argc;
	int				exit_status;
	t_env			*env;
	t_lexer			*lexer;
	t_parser		*parser;

}					t_shell;

typedef struct s_info
{
	char			*content;
	int				quote_type;
}					t_info;

// builtins
void				ft_cd(t_shell *msh, char *path);
void				ft_echo(char **cmd);
void				ft_env(t_shell *msh);
void				ft_exit(t_shell *msh, char **cmd);
void				ft_pwd(t_shell *msh);
void				ft_unset(t_shell *msh, char **cmd);
// export
int					ft_export(t_shell *msh, char **cmd);
int					is_valid_identifier(char *s);
void				print_sorted_env(t_env *env);
void				print_export_line(t_env *node);
void				print_export_error(char *arg, char *key, char *val);
void				export_set_var(t_env **env, char *arg);
void				get_export_key_value(char *arg, char **key, char **val);

// parser
t_lexer				*new_lex(const char *s, int type);
void				append_lex(t_lexer **head, t_lexer *new_lex);
t_info				word_read_quotes(const char **str);
char				*word_read(const char **str);

// executor
char				*get_cmd_path(char *cmd, t_env *env);
char				**env_to_array(t_shell *msh);
int					is_builtin(char *cmd);
int					setup_redirections(t_parser *cmd);
void				handle_execution(t_shell *msh, t_parser *node, int *fd_in);
void				executer(t_shell *msh);
void				exec_cmd(t_shell *msh, char **cmd);
void				exec_builtin(t_shell *msh, char **cmd);
void				child_routine(t_shell *msh, t_parser *node, int fd_in,
						int pipefd[2]);
int					parent_routine(t_shell *msh, t_parser *node, int fd_in,
						int pipefd[2]);
int					handle_dollar_literal(const char *str, char **result,
						int i);
int					handle_exit_status(t_shell *msh, char **result);
int					handle_variable_exp(t_shell *msh, const char *str,
						char **res, int i);

// lexer / parser
t_lexer				*handle_redirection_token(t_shell *msh, t_parser *token,
						t_lexer *lex);
int					handle_heredoc_pipe(t_shell *msh, const char *limiter);
void				tokenize_line(t_shell *shell, const char *s);
void				clean_empty_command(t_parser **token);
t_parser			*pnew(void);
void				pappend(t_parser **head, t_parser *newp);
void				append_token_cmd(char **dst, const char *token);
void				parse_lexer(t_shell *shell);
void				free_lexer(t_lexer *line);
int					validate_tokens(t_lexer *lexer);
int					check_pipe_position(t_lexer *lex);
int					check_consecutive_pipes(t_lexer *lex);
int					check_redirection_targets(t_lexer *lex);
int					check_empty_commands(t_lexer *lex);
int					validate_lexer(t_lexer *lex);
void				add_cmd_arg(t_parser *node, char *arg);

// expansor
char				*get_env_value(t_shell *msh, const char *var_name);
char				*expand_exit_status(t_shell *msh);
int					get_var_name_len(const char *str);
char				*ft_charjoin(const char *s, char c);
char				*expand_variables(t_shell *msh, const char *str,
						int in_single_quotes);

// utils
int					count_words(char *str, char delim);
char				*remove_outer_quotes(char *word);
char				**split_comands(t_shell *msh, char *str, char delim);
void				increase_shlvl(t_shell *msh);
void				decrease_shlvl(t_shell *msh);

// env
void				init_minimal_env(t_shell *msh);
void				add_env_var(t_env **env, const char *var);
void				add_env_pair(t_env **env, const char *key,
						const char *value);

// env_utils
t_env				*env_find(t_env *env, char *key);
void				env_set(t_env **env, char *key, char *value);

void				sigint_handler(int sig);
void				init_env(t_shell *msh, char **envp);
void				init_shell(t_shell *msh, int argc, char **argv,
						char **envp);
void				free_env(t_env *env);
void				free_parser(t_parser *p);

#endif