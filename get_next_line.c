/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: frorella <frorella@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/19 13:37:16 by frorella          #+#    #+#             */
/*   Updated: 2024/12/05 11:04:49 by frorella         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*read_line(int fd, char *linereaded, char *buffer)
{
	int	readcheck;

	readcheck = 1;
	while (!(ft_strchr(linereaded, '\n')) && readcheck != 0)
	{
		readcheck = read(fd, buffer, BUFFER_SIZE);
		if (readcheck < 0)
		{
			free(linereaded);
			return (NULL);
		}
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
	char		*buffer;
	char		*line;
	static char	*linereaded = NULL;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buffer = (char *)malloc((BUFFER_SIZE + 1) * sizeof(char));
	if (!buffer)
		return (NULL);
	buffer[BUFFER_SIZE] = 0;
	linereaded = read_line(fd, linereaded, buffer);
	if (!linereaded)
		return (NULL);
	buffer = NULL;
	line = fill_line(linereaded);
	linereaded = set_line(linereaded);
	return (line);
}

/* #include <stdio.h>

int	main(void)
{
	char		*s;
	int			i;
	int			fd;

	fd = open("test", O_RDONLY);
	i = 0;
	while (i < 10)
	{
		s = get_next_line(fd);
		printf("line [%02d]: %s", i, s);
		free(s);
		s = 0;
		i++;
	}
	close(fd);
	return (0);
} */
