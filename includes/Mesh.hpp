/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Mesh.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 14:19:22 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/18 18:32:41 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <Utils.hpp>
#include <Shader.hpp>

struct	Vertex
{
	glm::vec3	Position;
	glm::vec3	Normal;
	glm::vec2	Texture;
	glm::vec3	Color;
};

class	Mesh
{
public:
	Mesh(const std::vector<Vertex>& vertices);
	Mesh(const Mesh& other);
	~Mesh();

	std::vector<Vertex>	vertices;
	std::vector<GLuint>	indices;
	

	//VAO
	void	create_vao(GLsizei n);
	void	set_vertex_attrib(GLuint array, GLuint buffer,
							GLuint index, GLint size,
							GLenum type, GLboolean is_normalized,
							GLsizei stride, void* offset);
	// EBO
	void	create_ebo(GLsizei n);
	void	set_ebo_data(GLuint ebo,
			GLuint array,
			void*	data,
			GLsizeiptr size, GLenum usage);

	// VBO
	void	create_vbo(GLsizei n);
	void	set_vbo_data(GLuint buffer,
						GLuint array,
						void* data, GLsizeiptr size, GLenum usage);

	void	Draw(void);

private:
	void				setMesh_();

	GLuint				_VAO;
	glm::mat4			_rotation;
	glm::mat4			_scaling;
	glm::mat4			_translation;
	GLuint				_VBO;
	GLuint				_EBO;
};
