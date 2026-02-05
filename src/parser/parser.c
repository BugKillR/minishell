/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkeskin <kkeskin@student.42istanbul.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/05 06:19:15 by kkeskin           #+#    #+#             */
/*   Updated: 2026/02/05 06:42:42 by kkeskin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static t_cmd	*init_cmd(void)
{
	t_cmd	*cmd;

	cmd = malloc(sizeof(t_cmd));
	cmd->argv = NULL;
	cmd->infile = NULL;
	cmd->outfile = NULL;
	cmd->append = 0;
	cmd->heredoc_limiter = NULL;
	cmd->next = NULL;
	return (cmd);
}

static void	add_arg(t_cmd *cmd, char *arg)
{
	char	*new_argv;
	int		len;
	int		i;

	len = 0;
	i = 0;
	while (cmd->argv && cmd->argv[len])
		len++;
	new_argv = malloc(sizeof(char *) * (len + 2));
	while (i < len)
	{
		new_argv[i] = cmd->argv[i];
		i++;
	}
	new_argv[len] = ft_strdup(arg);
	new_argv[len + 1] = NULL;
	free(cmd->argv);
	cmd->argv = new_argv;
}

t_cmd	*parse_tokens(t_token *tokens)
{
	t_cmd	*cmd_list;
	t_cmd	*current;
	t_cmd	*cmd;

	cmd_list = NULL;
	current = NULL;
	cmd = NULL;
	while (tokens)
	{
		cmd = init_cmd();
		add_cmd_nack(&)
	}
}
