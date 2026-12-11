/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Object.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 14:39:24 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/11 14:38:55 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <Object.hpp>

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
	this->_buffer_objs.resize(n, 0);
	glGenBuffers(n, this->_buffer_objs.data());
}

void	Object::create_ebo(GLsizei n)
{
	this->_index_buffer.resize(n, 0);
	glGenBuffers(n, this->_index_buffer.data());
}

void	Object::set_ebo_data(GLuint ebo,
							GLuint array,
							void*	data,
							GLsizeiptr size, GLenum usage)
{
	glBindVertexArray(array);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, size, data, usage);
	glBindVertexArray(0);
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

const std::vector<GLuint>&	Object::getVBO(void) const
{
	return this->_buffer_objs;
}

const std::vector<GLuint>&	Object::getVAO(void) const
{
	return this->_vertex_arrays;
}

const std::vector<GLuint>&	Object::getEOB(void) const
{
	return this->_index_buffer;
}
