/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ousdiall <ousdiall@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/18 16:43:00 by ousdiall          #+#    #+#             */
/*   Updated: 2025/10/19 13:11:04 by ousdiall         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/pipex.h"

int	main(int argc, char **argv, char **envp)
{
	int	infile;
	int	outfile;

	check_argc(argc);
	infile = open_infile(argv[1]);
	outfile = open_outfile(argv[argc - 1]);
	exec_pipex(argv, envp, infile, outfile);
	close(infile);
	close(outfile);
	return (0);
}
