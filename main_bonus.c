/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pking <marvin@d42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/01 16:39:51 by pking             #+#    #+#             */
/*   Updated: 2026/03/01 17:26:40 by pking            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// This main was created by pking

#include "get_next_line.h"
#include <stdio.h>

int	main(void)
{
	int fd1;
	int fd2;
	char *line;

	fd1 = open("test1.txt", O_RDONLY);
	fd2 = open("test2.txt", O_RDONLY);
	if ( fd1 == -1 || fd2 == -1)
	{
		printf("Error: Failed to open the file\n");
		return (1);
	}
	while ((line = get_next_line(fd1)) != NULL)
	{
		printf("%s", line);
		free (line);
	}
	close(fd1);
	while ((line = get_next_line(fd2)) != NULL)
	{
		printf("%s", line);
		free (line);
	}
	close(fd2);
	return (0);
}

int main (void)
{
	int fd1;
	int fd2;
	char *line;
	
	fd1 = open("test1.txt", O_RDONLY);
	fd2 = open("test2.txt", O_RDONLY);

	if (fd1 == -1 || fd2 == -1)
	{
		printf("Error opening files 1 or 2");
		return (1);
	}

	while ((line = get_next_line(fd1)))
	{
		printf("%s", line);
		free(line);
	}

}
