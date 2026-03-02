/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_og.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pking <marvin@d42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/01 16:39:51 by pking             #+#    #+#             */
/*   Updated: 2026/03/01 17:26:17 by pking            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// This main was created by pking

#include "get_next_line.h"
#include <stdio.h>

int	main(void)
{
	int fd;
	char *line;

	fd = open("test1.txt", O_RDONLY);
	if ( fd == -1)
	{
		printf("Error: Failed to open the file\n");
		return (1);
	}
	while ((line = get_next_line(fd)))
	{
		printf("%s", line);
		free (line);
	}
	close(fd);
	return (0);
}

int main2 (void)
{
	int fd;
	char *line;
	
	fd = open ("test1.txt", O_RDONLY);
	if (fd == -1)
	{
		printf("Error in opening file");
		return (1);
	}

	while ((line = get_next_line(fd)))
	{
		printf("%s", line);
		free(line);
	}
	close(fd);
	return (0);
}

