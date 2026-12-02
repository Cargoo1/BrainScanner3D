/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   VertexArrayObj.cpp                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 17:04:35 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/02 17:37:27 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "VertexBufferObj.h"

VertexBufferObj::VertexBufferObj() : _id(0)
{

}

VertexBufferObj::~VertexBufferObj()
{

}

VertexBufferObj::VertexBufferObj(const VertexBufferObj& other) : _id(other._id), _obj_data(other._obj_data)
{

}

std::vector<GLfloat>&	VertexBufferObj::getObjData(void)
{
	return this->_obj_data;
}

GLuint&	VertexBufferObj::getId(void)
{
	return this->_id;
}
