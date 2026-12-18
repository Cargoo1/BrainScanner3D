/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Mesh.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 14:39:24 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/18 18:32:31 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <Mesh.hpp>

Mesh::Mesh(const std::vector<Vertex>& mesh_vertices) : vertices(mesh_vertices)
{
	this->setMesh_();
}

Mesh::Mesh(const Mesh& other) : vertices(other.vertices), indices(other.indices),
								_VAO(other._VAO),
								_VBO(other._VBO)
{

}

Mesh::~Mesh()
{
	glDeleteBuffers(1, &this->_VBO);
	//glDeleteBuffers(1, &this->_EBO);
	glDeleteVertexArrays(1, &this->_VAO);
}


void	Mesh::setMesh_()
{
	this->create_vao(1);
	this->create_vbo(1);
	//this->create_ebo(1);
	this->set_vbo_data(this->_VBO, this->_VAO, &this->vertices[0], sizeof(Vertex) * this->vertices.size(), GL_STATIC_DRAW);
	//this->set_ebo_data(this->_EBO, this->_VAO, &this->indices[0], sizeof(GLuint) * this->indices.size(), GL_STATIC_DRAW);
	this->set_vertex_attrib(this->_VAO, this->_VBO, 0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
	this->set_vertex_attrib(this->_VAO, this->_VBO, 1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)(3 * sizeof(GLfloat)));
	this->set_vertex_attrib(this->_VAO, this->_VBO, 2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)(6 * sizeof(GLfloat)));
	this->set_vertex_attrib(this->_VAO, this->_VBO, 3, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)(8 * sizeof(GLfloat)));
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

void	Mesh::Draw()
{
	glBindVertexArray(this->_VAO);
	glDrawArrays(GL_TRIANGLES, 0, this->vertices.size());
}
