/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkeskin <kkeskin@student.42istanbul.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 18:38:43 by kkeskin           #+#    #+#             */
/*   Updated: 2026/02/05 06:35:27 by kkeskin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "include/Libft/libft.h"
#include <signal.h>
#include <stdio.h>
#include <readline/readline.h>
#include <readline/history.h>
#include <unistd.h>

typedef struct s_content
{
	const char	*prompt;
}				t_content;

typedef enum e_token_type
{
	T_WORD,
	T_PIPE,
	T_REDIR_IN,
	T_REDIR_OUT,
	T_APPEND,
	T_HEREDOC
}			t_token_type;

typedef struct s_token
{
	char			*str;
	t_token_type	type;
	struct s_token	*next;
}				t_token;

typedef struct s_cmd
{
	char			**argv;
	char			*infile;
	char			*outfile;
	int				append;
	char			*heredoc_limiter;
	struct s_cmd	*next;
}				t_cmd;

void		handle_sigint(int sig);
const char	*generate_prompt(char *envp[]);
t_token		*tokenize(char *line);
void		echo(const char *in, const char *flag);