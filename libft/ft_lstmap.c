/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstmap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kexu <kexu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 15:05:13 by kexu              #+#    #+#             */
/*   Updated: 2025/11/21 10:28:40 by kexu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/*
Description:
Iterates throuth the list 'lst', applies the function 'f' to each node's
content, and creates a new list resulting of the successive applications of the
function 'f'. The 'del' function is used to delete the content of a node if
needed.
Return value:
The new list. NULL if the allocation fails.
*/

static t_list	*lstmap_loop(t_list *lst, void *(*f)(void *),
		void (*del)(void *))
{
	t_list	*new;
	t_list	*node;
	void	*content;

	new = NULL;
	while (lst)
	{
		content = f(lst->content);
		if (!content)
		{
			ft_lstclear(&new, del);
			return (NULL);
		}
		node = ft_lstnew(content);
		if (!node)
		{
			del(content);
			ft_lstclear(&new, del);
			return (NULL);
		}
		ft_lstadd_back(&new, node);
		lst = lst->next;
	}
	return (new);
}

t_list	*ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *))
{
	if (!f || !del)
		return (NULL);
	return (lstmap_loop(lst, f, del));
}
