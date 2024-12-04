/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: frorella <frorella@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/19 13:38:06 by frorella          #+#    #+#             */
/*   Updated: 2024/12/03 14:23:39 by frorella         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_strchr(char *s, int c)
{
	if (!s)
		return (NULL);
	while (*s != '\0')
	{
		if (*s == (char) c)
			return ((char *) s);
		s++;
	}
	if (*s == (char) c)
		return ((char *) s);
	return (NULL);
}

size_t	ft_strlen(char *s)
{
	size_t	i;

	if (!s)
		return (0);
	i = 0;
	while (s[i] != '\0')
		i++;
	return (i);
}

/* void	*ft_memcpy(void *dest, void *src, size_t n)
{
	const unsigned char	*asrc;
	unsigned char		*bdest;
	size_t				i;

	i = 0;
	if (dest == NULL && src == NULL)
		return (NULL);
	asrc = (const unsigned char *) src;
	bdest = (unsigned char *) dest;
	while (i < n)
	{
		bdest[i] = asrc[i];
		i++;
	}
	return (dest);
} */

char	*ft_strjoin(char *str1, char *str2)
{
	size_t		i;
	size_t		j;
	char		*out;

	if (!str1)
	{
		str1 = (char *)malloc(sizeof(char) * 1);
		str1[0] = '\0';
	}
	if (!str2)
		return (NULL);
	out = malloc(sizeof(char) * (ft_strlen(str1) + ft_strlen(str2) + 1));
	if (!out)
		return (NULL);
	i = 0;
	j = 0;
	while (str1[i])
		out[j++] = str1[i++];
	i = 0;
	while (str2[i])
		out[j++] = str2[i++];
	out[j] = '\0';
	free(str1);
	return (out);
}
