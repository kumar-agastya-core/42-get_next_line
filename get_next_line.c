/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkumar <kkumar@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/05 16:48:02 by kkumar            #+#    #+#             */
/*   Updated: 2026/03/08 16:16:29 by kkumar           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*read_and_store(int fd, char *store)
{
	char	*buf;
	ssize_t	bytes;

	buf = malloc((size_t)BUFFER_SIZE + 1);
	if (!buf)
		return (free(store), NULL);
	bytes = 1;
	while (!ft_strchr(store, '\n') && bytes != 0)
	{
		bytes = read(fd, buf, BUFFER_SIZE);
		if (bytes == -1)
		{
			free(buf);
			free(store);
			return (NULL);
		}
		buf[bytes] = '\0';
		store = ft_strjoin(store, buf);
		if (!store)
			return (free(buf), NULL);
	}
	free(buf);
	return (store);
}

static char	*extract_line(char *store)
{
	size_t	i;

	if (!store || !store[0])
		return (NULL);
	i = 0;
	while (store[i] && store[i] != '\n')
		i++;
	return (ft_substr(store, 0, i + (store[i] == '\n')));
}

static char	*clean_store(char *store)
{
	size_t	i;
	char	*new;

	i = 0;
	while (store[i] && store[i] != '\n')
		i++;
	if (!store[i])
	{
		free(store);
		return (NULL);
	}
	new = ft_substr(store, i + 1, ft_strlen(store + i + 1));
	free(store);
	return (new);
}

char	*get_next_line(int fd)
{
	static char	*store;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	store = read_and_store(fd, store);
	if (!store)
		return (NULL);
	line = extract_line(store);
	if (!line)
	{
		free(store);
		store = NULL;
		return (NULL);
	}
	store = clean_store(store);
	return (line);
}
