/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: frorella <frorella@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/12 13:03:42 by frorella          #+#    #+#             */
/*   Updated: 2024/12/12 13:12:47 by frorella         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*read_line(int fd, char *linereaded)
{
	char	*buffer;
	ssize_t	readcheck;

	buffer = (char *)malloc((BUFFER_SIZE + 1) * sizeof(char));
	if (!buffer)
		return (NULL);
	readcheck = 1;
	while (!(ft_strchr(linereaded, '\n')) && readcheck != 0)
	{
		readcheck = read(fd, buffer, BUFFER_SIZE);
		if (readcheck < 0)
		{
			free(linereaded);
			free(buffer);
			return (NULL);
		}
		buffer[readcheck] = 0;
		linereaded = ft_strjoin(linereaded, buffer);
	}
	free(buffer);
	return (linereaded);
}

static char	*fill_line(char *linereaded)
{
	int		i;
	char	*linefilled;

	i = 0;
	if (linereaded[0] == 0)
		return (NULL);
	while (linereaded[i] != '\0' && linereaded[i] != '\n')
		i++;
	linefilled = (char *)malloc((i + 2) * sizeof(char));
	if (!linefilled)
		return (NULL);
	i = 0;
	while (linereaded[i] != '\0' && linereaded[i] != '\n')
	{
		linefilled[i] = linereaded[i];
		i++;
	}
	if (linereaded[i] == '\n')
	{
		linefilled[i] = linereaded[i];
		i++;
	}
	linefilled[i] = '\0';
	return (linefilled);
}

static char	*set_line(char *linereaded)
{
	int		i;
	int		j;
	char	*linerest;

	i = 0;
	while (linereaded[i] != '\0' && linereaded[i] != '\n')
		i++;
	if (!linereaded[i])
	{
		free(linereaded);
		return (NULL);
	}
	linerest = (char *) malloc ((ft_strlen(linereaded) - i + 1) * sizeof(char));
	if (!linerest)
		return (NULL);
	i++;
	j = 0;
	while (linereaded[i] != '\0')
		linerest[j++] = linereaded[i++];
	linerest[j] = '\0';
	free(linereaded);
	return (linerest);
}

char	*get_next_line(int fd)
{
	char		*line;
	static char	*linereaded[1024];

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	linereaded[fd] = read_line(fd, linereaded[fd]);
	if (!linereaded[fd])
		return (NULL);
	line = fill_line(linereaded[fd]);
	linereaded[fd] = set_line(linereaded[fd]);
	return (line);
}
