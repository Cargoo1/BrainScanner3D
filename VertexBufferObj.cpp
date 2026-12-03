/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   VertexBufferObj.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 17:04:35 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/03 16:32:06 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "VertexBufferObj.h"

VertexBufferObj::VertexBufferObj(GLuint n, const std::vector<GLfloat>& data) : _buffer(0), _obj_data(data)
{
	(void)n;
}

VertexBufferObj::~VertexBufferObj()
{

}

VertexBufferObj::VertexBufferObj(const VertexBufferObj& other) : _buffer(other._buffer), _obj_data(other._obj_data)
{

}

std::vector<GLfloat>&	VertexBufferObj::getObjData(void)
{
	return this->_obj_data;
}

GLuint&	VertexBufferObj::getId(void)
{
	return this->_buffer;
}
