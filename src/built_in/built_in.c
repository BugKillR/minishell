/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   built_in.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkeskin <kkeskin@student.42istanbul.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 18:17:33 by kkeskin           #+#    #+#             */
/*   Updated: 2026/02/04 19:13:26 by kkeskin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../Libft/libft.h"

void	echo(const char *in, const char *flag)
{
    if (flag && *flag == 'n')
        ft_putstr_fd((char *)in, 1);
    else
        ft_putendl_fd((char *)in, 1);
}
