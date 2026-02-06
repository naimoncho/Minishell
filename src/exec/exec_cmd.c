/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncheniou <ncheniou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 13:08:42 by ncheniou          #+#    #+#             */
/*   Updated: 2025/12/15 13:08:44 by ncheniou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

void	exec_builtin(t_shell *msh, char **cmd)
{
	if (ft_strcmp(cmd[0], "echo") == 0)
		ft_echo(cmd);
	else if (ft_strcmp(cmd[0], "cd") == 0)
		ft_cd(msh, cmd[1]);
	else if (ft_strcmp(cmd[0], "pwd") == 0)
		ft_pwd(msh);
	else if (ft_strcmp(cmd[0], "export") == 0)
		ft_export(msh, cmd);
	else if (ft_strcmp(cmd[0], "unset") == 0)
		ft_unset(msh, cmd);
	else if (ft_strcmp(cmd[0], "env") == 0)
		ft_env(msh);
	else if (ft_strcmp(cmd[0], "exit") == 0)
		ft_exit(msh, cmd);
}

static void	handle_exec_error(char *cmd)
{
	if (ft_strchr(cmd, '/'))
	{
		if (access(cmd, F_OK) != 0)
		{
			ft_putstr_fd("minishell: ", 2);
			ft_putstr_fd(cmd, 2);
			ft_putendl_fd(": No such file or directory", 2);
		}
		else
		{
			ft_putstr_fd("minishell: ", 2);
			ft_putstr_fd(cmd, 2);
			ft_putendl_fd(": Permission denied", 2);
		}
		exit(127);
	}
	ft_putstr_fd("minishell: command not found: ", 2);
	ft_putendl_fd(cmd, 2);
	exit(127);
}

static void	exec_external(t_shell *msh, char **cmd)
{
	char	*cmd_path;
	char	**envp;

	cmd_path = get_cmd_path(cmd[0], msh->env);
	if (!cmd_path)
		handle_exec_error(cmd[0]);
	envp = env_to_array(msh);
	execve(cmd_path, cmd, envp);
	perror("execve");
	ft_memfree(cmd_path);
	ft_memfree_all(envp);
	exit(126);
}

void	handle_execution(t_shell *msh, t_parser *node, int *fd_in)
{
	int		pipefd[2];
	pid_t	pid;

	pipefd[0] = -1;
	pipefd[1] = -1;
	if (node->next && pipe(pipefd) == -1)
		return ;
	pid = fork();
	if (pid == -1)
		return ;
	if (pid == 0)
		child_routine(msh, node, *fd_in, pipefd);
	*fd_in = parent_routine(msh, node, *fd_in, pipefd);
}

void	exec_cmd(t_shell *msh, char **cmd)
{
	if (is_builtin(cmd[0]))
		exec_builtin(msh, cmd);
	else
		exec_external(msh, cmd);
}
