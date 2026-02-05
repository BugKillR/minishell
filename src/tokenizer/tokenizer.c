/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkeskin <kkeskin@student.42istanbul.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/05 04:57:25 by kkeskin           #+#    #+#             */
/*   Updated: 2026/02/05 06:31:36 by kkeskin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static t_token	*new_token(char *str, t_token_type type)
{
	t_token	*token;

	token = malloc(sizeof(t_token));
	token->str = str;
	token->type = type;
	token->next = NULL;
	return (token);
}

static void	token_add_back(t_token **lst, t_token *new)
{
	t_token	*tmp;

	tmp = NULL;
	if (!*lst)
		*lst = new;
	else
	{
		tmp = *lst;
		while (tmp->next)
			tmp = tmp->next;
		tmp->next = new;
	}
}

char	*read_word(char *line, int *i)
{
	int		start;
	char	quote;

	start = *i;
	while (line[*i] && !ft_isspace(line[*i]) && !ft_strchr("|<>", line[*i]))
	{
		if (line[*i] == '\'' || line[*i] == '"')
		{
			quote = line[(*i)++];
			while (line[*i] && line[*i] != quote)
				(*i)++;
			if (line[*i] == quote)
				(*i)++;
		}
		else
			(*i)++;
	}
	return (ft_substr(line, start, *i - start));
}

static t_token_type	check_operator(const char *line, int *i)
{
	if (line[*i] == '|' && ++(*i))
		return (T_PIPE);
	if (line[*i] == '<')
	{
		if (line[*i + 1] == '<')
			return (*i += 2, T_HEREDOC);
		return (*i += 1, T_REDIR_IN);
	}
	if (line[*i] == '>')
	{
		if (line[*i + 1] == '>')
			return (*i += 2, T_APPEND);
		return (*i += 1, T_REDIR_OUT);
	}
	return (T_WORD);
}

static char	*clean_token(char *str)
{
	char	*res;
	int		i;
	int		j;
	char	quote;

	res = malloc(ft_strlen(str) + 1);
	i = 0;
	j = 0;
	quote = 0;
	while (str[i])
	{
		if (!quote && (str[i] == '\'' || str[i] == '"'))
			quote = str[i++];
		else if (quote && str[i] == quote)
		{
			quote = 0;
			i++;
		}
		else
			res[j++] = str[i++];
	}
	res[j] = '\0';
	return (res);
}

static void	strip_quotes(t_token *head)
{
	t_token	*tmp;
	char	*clean;

	tmp = head;
	while (tmp != NULL)
	{
		if (tmp->type == T_WORD)
		{
			clean = clean_token(tmp->str);
			free(tmp->str);
			tmp->str = clean;
		}
		tmp = tmp->next;
	}
}

t_token	*tokenize(char *line)
{
	t_token_type	type;
	t_token			*head;
	char			*word;
	int				i;

	head = NULL;
	i = 0;
	while (line[i])
	{
		if (ft_isspace(line[i]))
			i++;
		else if (ft_strchr("|<>", line[i]))
		{
			type = check_operator(line, &i);
			token_add_back(&head, new_token(ft_strdup(""), type));
		}
		else
		{
			word = read_word(line, &i);
			token_add_back(&head, new_token(word, T_WORD));
		}
	}
	strip_quotes(head);
	return (head);
}

// Do not forget to free tokens!!