/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Shader.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 16:59:55 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/19 20:38:45 by acamargo         ###   ########.fr       */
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


	GLuint	getShaderObj(void) const;

	void	useShader(void) const;
	void	setMat4(const char* name, const glm::mat4& mat) const;
	void	setVec3(const char* name, const glm::vec3& vec) const;
	void	setMat3(const char* name, const glm::mat3& mat) const;

private:
	void	CreateShaderObj_(void);
	GLuint	CompileShader_(GLenum shader_type, const std::string& shader_source);

	std::string	_vertex_shader;
	std::string	_fragment_shader;
	GLuint	_shader_obj;
};
