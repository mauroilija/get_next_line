/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: milija-h <milija-h@student.42vienna.c      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 16:41:47 by milija-h          #+#    #+#             */
/*   Updated: 2025/05/15 16:41:48 by milija-h         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <fcntl.h>
# include <stddef.h>
# include <sys/types.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 100000
# endif

char	*get_next_line(int fd);
char	*print_line(char *stash);
char	*clean_stash(char *stash);
char	*free_stash_if_line_null(char *stash, char *line);
void	*ft_edge_cases(int fd, char *stash, ssize_t *read_bytes);
char	*ft_strchr(const char *str, int c);
size_t	ft_strlen(const char *s);
char	*strjoin_free(char *s1, char *s2);
char	*ft_strdup(const char *src);
size_t	ft_strlcpy(char *dest, const char *src, size_t len);

#endif
