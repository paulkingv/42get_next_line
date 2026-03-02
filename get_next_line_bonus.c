/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pking <pking@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/09 19:09:29 by pking             #+#    #+#             */
/*   Updated: 2026/03/01 17:12:50 by pking            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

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

char	*get_next_line(int fd)
{
	static char	*stash[1024];
	char		*line;
	ssize_t		bytes_read;

	bytes_read = 1;
	if (fd < 0 || fd >= 1024 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!stash[fd])
		stash[fd] = ft_calloc(1, sizeof(char));
	if (!stash[fd])
		return (NULL);
	stash[fd] = read_and_stash(fd, &bytes_read, stash[fd]);
	if (!stash[fd])
		return (NULL);
	line = extract_line(stash[fd]);
	stash[fd] = clean_stash(stash[fd]);
	return (line);
}
