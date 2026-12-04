/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Object.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 14:19:22 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/04 16:33:36 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include "Utils.h"

class	Object
{
public:
	Object();
	Object(const Object& other);
	~Object();
	void	create_vao(GLsizei n);
	void	set_vertex_attrib(GLuint array, GLuint buffer,
							GLuint index, GLint size,
							GLenum type, GLboolean is_normalized,
							GLsizei stride, void* offset);
	void	create_vbo(GLsizei n);
	void	set_vbo_data(GLuint buffer,
						GLuint array,
						void* data, GLsizeiptr size, GLenum usage);
	const std::vector<GLuint>&	getBufferObjs(void);
	const std::vector<GLuint>&	getVertexArrays(void);
private:
	std::vector<GLuint>	_vertex_arrays;
	std::vector<GLuint>	_buffer_objs;
};
