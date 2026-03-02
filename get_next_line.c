/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pking <pking@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/09 19:09:29 by pking             #+#    #+#             */
/*   Updated: 2026/03/01 16:32:58 by pking            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

// append_buf is used to join the stash and the line that we have read in read_and_stash
static char	*append_buf(char *stash, char *buf)
{
	char	*new_stash;

	new_stash = ft_strjoin(stash, buf);
	if (!new_stash)
	{
		free(stash);
		return (NULL);
	}
	free(stash);
	return (new_stash);
}

// read_and_stash is used to read until we have a newline character inside our stash
static char	*read_and_stash(int fd, ssize_t *bytes_read, char *stash)
{
	char	*buf;

	buf = malloc(BUFFER_SIZE + 1);
	if (!buf)
		return (NULL);
	while (!ft_strchr(stash, '\n') && *bytes_read > 0)
	{
		*bytes_read = read(fd, buf, BUFFER_SIZE);
		if (*bytes_read <= 0)
			break ;
		buf[*bytes_read] = '\0';
		stash = append_buf(stash, buf);
		if (!stash)
		{
			free(buf);
			return (NULL);
		}
	}
	free(buf);
	if (*bytes_read == -1)
	{
		free(stash);
		return (NULL);
	}
	return (stash);
}

// extract_line is used to remove up to and including the newline char, but does not edit stash
static char	*extract_line(char *stash)
{
	char	*extracted;
	int		i;

	i = 0;
	if (!stash || stash[0] == '\0')
		return (NULL);
	while (stash[i] && stash[i] != '\n')
		i++;
	if (stash[i] == '\n')
	{
		extracted = ft_substr(stash, 0, i + 1);
		if (!extracted)
			return (NULL);
	}
	else
	{
		extracted = ft_substr(stash, 0, i);
		if (!extracted)
			return (NULL);
	}
	return (extracted);
}

// clean_stash is basically a negative extract_line, it sets stash equal to the characters that follow the first \n that we find in the fd (fd = the file we are reading from)
static char	*clean_stash(char *stash)
{
	char	*new_stash;
	int		i;
	int		j;

	i = 0;
	j = 0;
	if (!stash)
		return (NULL);
	while (stash[i] && stash[i] != '\n')
		i++;
	if (!stash[i])
	{
		free(stash);
		return (NULL);
	}
	i += 1;
	while (stash[j])
		j++;
	new_stash = ft_substr(stash, i, (j - i));
	free(stash);
	return (new_stash);
}

//principle function, calls everything else, and returns the line from extract_line 
char	*get_next_line(int fd)
{
	static char	*stash = NULL;
	char		*line;
	ssize_t		bytes_read;

	bytes_read = 1;
	if (fd < 0 || fd >= 1024 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!stash)
		stash = ft_calloc(1, sizeof(char));
	if (!stash)
		return (NULL);
	stash = read_and_stash(fd, &bytes_read, stash);
	if (!stash)
		return (NULL);
	line = extract_line(stash);
	stash = clean_stash(stash);
	return (line);
}
