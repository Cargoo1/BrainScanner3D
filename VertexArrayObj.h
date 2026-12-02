/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   VertexArrayObj.h                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 17:38:38 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/02 17:41:18 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include "Utils.h"

class	VertexArrayObj
{
public:
	VertexArrayObj();
	VertexArrayObj(VertexArrayObj const& other);
	~VertexArrayObj();

	GLuint&					getId(void);
private:
	GLuint					_id;
};
