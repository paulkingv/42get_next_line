/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pking <pking@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/12 16:44:14 by pking             #+#    #+#             */
/*   Updated: 2026/03/01 16:34:05 by pking            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_strjoin(char const *s1, char const *s2)
{
	size_t	s1_len;
	size_t	s2_len;
	int		i;
	int		j;
	char	*concat_string;

	s1_len = (ft_strchr(s1, '\0') - s1);
	s2_len = (ft_strchr(s2, '\0') - s2);
	i = 0;
	j = 0;
	concat_string = (char *)malloc((s1_len + s2_len + 1) * sizeof(char));
	if (!concat_string)
		return (NULL);
	while (s1[i] != '\0')
	{
		concat_string[i] = s1[i];
		i++;
	}
	while (s2[j] != '\0')
	{
		concat_string[i + j] = s2[j];
		j++;
	}
	concat_string[i + j] = '\0';
	return (concat_string);
}

char	*ft_strchr(const char *s, int c)
{
	int	i;

	i = 0;
	while (s[i] != '\0')
	{
		if (s[i] == (char)c)
			return ((char *)&s[i]);
		i++;
	}
	if ((char)c == '\0')
		return ((char *)&s[i]);
	return (NULL);
}

void	*ft_calloc(size_t nmemb, size_t size)
{
	void	*ptr_m;
	size_t	i;

	i = 0;
	if (nmemb > 0 && size > 0 && nmemb > (size_t)-1 / size)
		return (NULL);
	ptr_m = malloc(nmemb * size);
	if (!ptr_m)
		return (NULL);
	while (i < (nmemb * size))
	{
		((unsigned char *)ptr_m)[i] = 0;
		i++;
	}
	return (ptr_m);
}

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	size_t	s_len_i;
	char	*substr;

	if (!s)
		return (NULL);
	s_len_i = 0;
	while (s[s_len_i] != '\0')
		s_len_i++;
	if (start >= s_len_i)
	{
		substr = ft_calloc(1, sizeof(char));
		return (substr);
	}
	if (len > s_len_i - start)
		len = s_len_i - start;
	substr = (char *)ft_calloc((len + 1), sizeof(char));
	if (!substr)
		return (NULL);
	s_len_i = 0;
	while (s_len_i < len && s[start + s_len_i] != '\0')
	{
		substr[s_len_i] = s[start + s_len_i];
		s_len_i++;
	}
	return (substr);
}
