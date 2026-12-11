/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Object.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 14:19:22 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/11 14:28:13 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include "Utils.hpp"

class	Object
{
public:
	Object();
	Object(const Object& other);
	~Object();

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

	const std::vector<GLuint>&	getVBO(void) const;
	const std::vector<GLuint>&	getEOB(void) const;
	const std::vector<GLuint>&	getVAO(void) const;
private:
	std::vector<GLuint>	_vertex_arrays;
	std::vector<GLuint>	_index_buffer;
	std::vector<GLuint>	_buffer_objs;
};
