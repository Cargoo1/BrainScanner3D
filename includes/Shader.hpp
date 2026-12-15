/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Shader.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 16:59:55 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/15 17:13:11 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <Utils.hpp>

class	Shader
{
public:
	Shader(const std::string& vertex_shader,
			const std::string& fragment_shader);
	Shader(const Shader& other);
	~Shader(void);


	GLuint	getShaderObj(void);

private:
	void	CreateShaderObj_(void);
	GLuint	CompileShader_(GLenum shader_type, const std::string& shader_source);

	std::string	_vertex_shader;
	std::string	_fragment_shader;
	GLuint	_shader_obj;
};
