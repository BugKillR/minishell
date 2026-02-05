/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prompt.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkeskin <kkeskin@student.42istanbul.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/05 02:34:55 by kkeskin           #+#    #+#             */
/*   Updated: 2026/02/05 02:54:24 by kkeskin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static const char	*getuser(char *envp[])
{
	const char		*user;
	unsigned int	i;

	i = 0;
	while (envp[i])
	{
		user = ft_strnstr(envp[i], "USER=", 5);
		if (user != NULL)
			return (user + 5);
		i++;
	}
	perror("Cannot find \"USER=\"");
	return ("unkwuser");
}

static const char	*get_home_dir(char *envp[])
{
	unsigned int	i;

	i = 0;
	while (envp[i])
	{
		if (ft_strnstr(envp[i], "HOME=", 5) != NULL)
			return (envp[i] + 5);
		i++;
	}
	return (NULL);
}

static const char	*getactivedir(char *envp[])
{
	const char	*home;
	const char	*join;
	char		*cwd;

	cwd = malloc(256);
	if (!cwd)
		return (NULL);
	cwd = getcwd(cwd, 256);
	if (!cwd)
		return (NULL);
	home = get_home_dir(envp);
	if (!home)
		return (cwd);
	if (ft_strncmp(cwd, home, ft_strlen(home)) == 0)
	{
		join = ft_strjoin("~", cwd + ft_strlen(home));
		return (free((void *)cwd), join);
	}
	return (cwd);
}

const char	*generate_prompt(char *envp[])
{
	const char	*user;
	const char	*user_plus_shell;
	const char	*dir;
	const char	*merge;
	const char	*prompt;

	user = getuser(envp);
	user_plus_shell = ft_strjoin(user, "@minihell:");
	dir = getactivedir(envp);
	merge = ft_strjoin(user_plus_shell, dir);
	free((void *)user_plus_shell);
	free((void *)dir);
	prompt = ft_strjoin(merge, "$ ");
	return (free((void *)merge), prompt);
}
