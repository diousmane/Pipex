/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ousdiall <ousdiall@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/18 16:43:00 by ousdiall          #+#    #+#             */
/*   Updated: 2025/10/19 13:12:22 by ousdiall         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/pipex.h"

static void	exec_cmd(char *cmd, char **envp)
{
	char	**args;
	char	*cmd_path;

	args = ft_split(cmd, ' ');
	if (!args || !args[0])
	{
		ft_putstr_fd("Error: invalid command\n", 2);
		exit(1);
	}
	cmd_path = get_cmd_path(args[0], envp);
	if (!cmd_path)
	{
		ft_putstr_fd("Error: command not found\n", 2);
		free_split(args);
		exit(1);
	}
	execve(cmd_path, args, envp);
	perror("execve");
	free(cmd_path);
	free_split(args);
	exit(1);
}

static void	exec_child(char **argv, char **envp, int infile, int *pipefd)
{
	close(pipefd[0]);
	dup2(infile, 0);
	dup2(pipefd[1], 1);
	exec_cmd(argv[2], envp);
}

static void	exec_parent(char **argv, char **envp, int outfile, int *pipefd)
{
	close(pipefd[1]);
	dup2(pipefd[0], 0);
	dup2(outfile, 1);
	exec_cmd(argv[3], envp);
}

void	exec_pipex(char **argv, char **envp, int infile, int outfile)
{
	int		pipefd[2];
	pid_t	pid;

	if (pipe(pipefd) == -1)
	{
		perror("pipe");
		return ;
	}
	pid = fork();
	if (pid == -1)
	{
		perror("fork");
		return ;
	}
	if (pid == 0)
		exec_child(argv, envp, infile, pipefd);
	else
		exec_parent(argv, envp, outfile, pipefd);
}
