/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ousdiall <ousdiall@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/18 16:46:36 by ousdiall          #+#    #+#             */
/*   Updated: 2025/10/20 11:25:26 by ousdiall         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include <unistd.h>
# include <stdlib.h>
# include <fcntl.h>
# include <sys/wait.h>
# include <stdio.h>
# include "../libft/libft.h"

void	check_argc(int argc);
int		open_infile(char *filename);
int		open_outfile(char *filename);
char	*find_path(char **envp);
char	*get_cmd_path(char *cmd, char **envp);
void	free_split(char **split);
void	exec_pipex(char **argv, char **envp, int infile, int outfile);
void	exec_cmd(char *cmd, char **envp);
void	exec_child(char **argv, char **envp, int infile, int *pipefd);
void	exec_parent(char **argv, char **envp, int outfile, int *pipefd);
void	exec_pipex(char **argv, char **envp, int infile, int outfile);

#endif