/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ousdiall <ousdiall@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/18 16:43:00 by ousdiall          #+#    #+#             */
/*   Updated: 2025/10/19 12:49:11 by ousdiall         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/pipex.h"

char	*find_path(char **envp)
{
	int	i;

	i = 0;
	while (envp[i])
	{
		if (ft_strncmp(envp[i], "PATH=", 5) == 0)
			return (envp[i] + 5);
		i++;
	}
	return (NULL);
}

static char	*check_path(char *path, char *cmd)
{
	char	*temp;
	char	*full_path;

	temp = ft_strjoin(path, "/");
	full_path = ft_strjoin(temp, cmd);
	free(temp);
	if (access(full_path, F_OK | X_OK) == 0)
		return (full_path);
	free(full_path);
	return (NULL);
}

char	*get_cmd_path(char *cmd, char **envp)
{
	char	*path_line;
	char	**all_paths;
	char	*result;
	int		i;

	path_line = find_path(envp);
	if (!path_line)
		return (NULL);
	all_paths = ft_split(path_line, ':');
	i = 0;
	while (all_paths[i])
	{
		result = check_path(all_paths[i], cmd);
		if (result)
		{
			free_split(all_paths);
			return (result);
		}
		i++;
	}
	free_split(all_paths);
	return (NULL);
}
