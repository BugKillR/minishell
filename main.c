/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkeskin <kkeskin@student.42istanbul.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 18:22:26 by kkeskin           #+#    #+#             */
/*   Updated: 2026/02/05 06:15:13 by kkeskin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <stdio.h>
#include <readline/readline.h>
#include <readline/history.h>
#include <unistd.h>

static void print_tokens(t_token *list)
{
	while (list)
	{
		printf("TOKEN: %-10s TYPE: %d\n", list->str, list->type);
		list = list->next;
	}
}

static void	update(const char *prompt)
{
	while (1)
	{
		char 	*line;
		t_token	*tokens;
		
		line = readline(prompt);
		if (!line || !ft_strncmp(line, "exit", 4))
		{
			printf("exit\n");
			free(line);
			exit (0);
		}
		if (*line)
		{
			add_history(line);
			tokens = tokenize(line);
			print_tokens(tokens);
		}
		free(line);
	}
}

int	main(int argc, char *argv[], char *envp[])
{
	const char	*prompt;

	(void)argc;
	(void)argv;

	prompt = generate_prompt(envp);
	signal(SIGINT, handle_sigint);
	signal(SIGQUIT, SIG_IGN);
	//t_list		*collector;
	
	//collector = NULL;
	//ft_lstadd_back(&collector, ft_lstnew(prompt));
	update(prompt);
	return (rl_clear_history(), free((void *)prompt), 0);
}
