/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   VertexArrayObj.cpp                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 17:41:25 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/02 17:42:23 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "VertexArrayObj.h"

VertexArrayObj::VertexArrayObj()
{}

VertexArrayObj::~VertexArrayObj()
{}

VertexArrayObj::VertexArrayObj(const VertexArrayObj& other) : _id(other._id)
{}

GLuint&		VertexArrayObj::getId(void)
{
	return this->_id;
}
