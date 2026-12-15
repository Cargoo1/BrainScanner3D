/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Mesh.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 14:39:24 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/15 16:48:52 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <Mesh.hpp>

Mesh::Mesh(const std::vector<Vertex>& mesh_vertices,
		const std::vector<GLuint>& mesh_indices) : vertices(mesh_vertices), indices(mesh_indices)
{

}

Mesh::Mesh(const Mesh& other) : vertices(other.vertices), indices(other.indices),
								_VAO(other._VAO),
								_VBO(other._VBO)
{

}

Mesh::~Mesh()
{

}
void	Mesh::create_vao(GLsizei n)
{
	glGenVertexArrays(n, &this->_VAO);
}
void	Mesh::set_vertex_attrib(GLuint array, GLuint buffer,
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

void	Mesh::create_vbo(GLsizei n)
{
	glGenBuffers(n, &this->_VBO);
}

void	Mesh::create_ebo(GLsizei n)
{
	glGenBuffers(n, &this->_EBO);
}

void	Mesh::set_ebo_data(GLuint ebo,
							GLuint array,
							void*	data,
							GLsizeiptr size, GLenum usage)
{
	glBindVertexArray(array);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, size, data, usage);
	glBindVertexArray(0);
}


void	Mesh::set_vbo_data(GLuint buffer,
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
