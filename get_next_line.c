/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: milija-h <milija-h@student.42vienna.c      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 16:30:36 by milija-h          #+#    #+#             */
/*   Updated: 2025/05/15 16:30:38 by milija-h         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*print_line(char *stash)
{
	size_t	i;
	char	*line;

	i = 0;
	if (!stash || !stash[0])
		return (NULL);
	while (stash[i] != '\n' && stash[i] != '\0')
		i++;
	if (stash[i] == '\n')
		i++;
	line = (char *)malloc(i + 1);
	if (!line)
		return (NULL);
	ft_strlcpy(line, stash, i);
	return (line);
}

char	*clean_stash(char *stash)
{
	size_t	i;
	size_t	j;
	char	*new;

	i = 0;
	j = 0;
	if (!stash)
		return (NULL);
	while (stash[i] && stash[i] != '\n')
		i++;
	if (!stash[i])
		return (free(stash), NULL);
	i++;
	new = (char *)malloc(ft_strlen(stash + i) + 1);
	if (!new)
		return (free(stash), NULL);
	while (stash[i])
		new[j++] = stash[i++];
	new[j] = '\0';
	free(stash);
	return (new);
}

char	*free_stash_if_line_null(char *stash, char *line)
{
	if (!line)
	{
		free(stash);
		stash = NULL;
	}
	return (stash);
}

void	*ft_edge_cases(int fd, char *stash, ssize_t *read_bytes)
{
	if (fd < 0 || BUFFER_SIZE < 1)
		return (NULL);
	if (!stash)
		stash = ft_strdup("");
	if (!stash)
		return (NULL);
	*read_bytes = 1;
	return (stash);
}

char	*get_next_line(int fd)
{
	ssize_t		read_bytes;
	char		buffer[BUFFER_SIZE + 1];
	static char	*stash;
	char		*line;

	stash = ft_edge_cases(fd, stash, &read_bytes);
	if (!stash)
		return (NULL);
	while (!ft_strchr(stash, '\n') && (read_bytes > 0))
	{
		read_bytes = read(fd, buffer, BUFFER_SIZE);
		if (read_bytes > 0)
		{
			buffer[read_bytes] = '\0';
			stash = strjoin_free(stash, buffer);
			if (!stash)
				return (NULL);
		}
	}
	if (read_bytes == -1)
		return (free(stash), NULL);
	line = print_line(stash);
	stash = clean_stash(stash);
	stash = free_stash_if_line_null(stash, line);
	return (line);
}

#include <stdio.h>
int	main(void)
{
	int	fd = 1; //open("test.txt", O_RDONLY);
	char	*result;
	if(fd < 0)
	{
		printf("Error Opening File!!\n");
		return (1);
	}
        else
		printf("File opened sucessfully!\n");
	while ((result = get_next_line(fd)) != NULL)
	{
		printf("%s", result);
		free(result);
	}
	close(fd);
	return (0);
}
