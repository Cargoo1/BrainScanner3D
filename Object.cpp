/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Object.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 14:39:24 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/04 16:33:17 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Object.h"

Object::Object()
{
}

Object::Object(const Object& other) : _vertex_arrays(other._vertex_arrays),
									_buffer_objs(other._buffer_objs)
{

}

Object::~Object()
{

}
void	Object::create_vao(GLsizei n)
{
	std::size_t	last_element = this->_vertex_arrays.size();
	this->_vertex_arrays.resize(n, 0);
	glGenVertexArrays(n, &this->_vertex_arrays.data()[last_element]);
}
void	Object::set_vertex_attrib(GLuint array, GLuint buffer,
		GLuint index, GLint size, GLenum type,
		GLboolean is_normalized,
		GLsizei stride, void* offset)
{
	glBindVertexArray(array);
	glBindBuffer(GL_ARRAY_BUFFER, buffer);
	glVertexAttribPointer(index, size, type, is_normalized, stride, offset);
	glEnableVertexAttribArray(index);
	glBindVertexArray(0);
}

void	Object::create_vbo(GLsizei n)
{
	this->_buffer_objs.resize(n);
	glGenBuffers(n, this->_buffer_objs.data());
}


void	Object::set_vbo_data(GLuint buffer,
							GLuint array,
							void* data,
							GLsizeiptr size, GLenum usage)
{
	glBindVertexArray(array);
	glBindBuffer(GL_ARRAY_BUFFER, buffer);
	glBufferData(GL_ARRAY_BUFFER,
				size,
				data,
				usage);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
}

const std::vector<GLuint>&	Object::getBufferObjs(void)
{
	return this->_buffer_objs;
}

const std::vector<GLuint>&	Object::getVertexArrays(void)
{
	return this->_vertex_arrays;
}
