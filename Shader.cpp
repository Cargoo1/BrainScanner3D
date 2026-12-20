/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Shader.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 17:04:10 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/19 20:40:21 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <Shader.hpp>

Shader::Shader(const std::string& vertex_shader,
			const std::string& fragment_shader) : _vertex_shader(vertex_shader),
												_fragment_shader(fragment_shader),
												_shader_obj(0)
{
	this->CreateShaderObj_();
}

Shader::Shader(const Shader& other) : _vertex_shader(other._vertex_shader),
									_fragment_shader(other._fragment_shader),
									_shader_obj(other._shader_obj)
{

}

Shader::~Shader(void)
{

}

GLuint	Shader::CompileShader_(GLenum shader_type, const std::string& shader_source)
{

	GLuint	shader_id = 0;
	if (shader_type == GL_VERTEX_SHADER)
		shader_id = glCreateShader(shader_type);
	else if (shader_type == GL_FRAGMENT_SHADER)
		shader_id = glCreateShader(shader_type);
	if (shader_id == 0)
		throw RenderError("Could not compile the shader");
	const char* src = shader_source.c_str();
	glShaderSource(shader_id,
					1,
					&src,
					nullptr);
	glCompileShader(shader_id);
	GLint	status = 0;
	glGetShaderiv(shader_id, GL_COMPILE_STATUS, &status);
	if (status == GL_FALSE)
	{
		std::string	error_log;
		GLsizei	log_length = 0;
		glGetShaderiv(shader_id, GL_INFO_LOG_LENGTH, &log_length);
		error_log.reserve(static_cast<std::size_t>(log_length));
		error_log.resize(static_cast<std::size_t>(log_length));
		glGetShaderInfoLog(shader_id, error_log.size(), &log_length, error_log.data());
		error_log = "Error : " + error_log;
		glDeleteShader(shader_id);
		throw RenderError(error_log);
	}
	return shader_id;
}

void	Shader::CreateShaderObj_()
{
	this->_shader_obj = glCreateProgram();
	if (!this->_shader_obj)
		throw RenderError("Error: Could not create a glProgram");
	std::ifstream	vs_file(this->_vertex_shader);
	std::ifstream	fs_file(this->_fragment_shader);
	if (!vs_file.is_open())
		throw RenderError("Error: Could not open vertex shader file");
	if (!fs_file.is_open())
		throw RenderError("Error: Could not open fragment shader file");
	std::stringstream	vs_data;
	std::stringstream	fs_data;
	vs_data << vs_file.rdbuf();
	fs_data << fs_file.rdbuf();
	std::string	vertex_shader(vs_data.str());
	std::string	fragment_shader(fs_data.str());
	GLuint	vs_id = this->CompileShader_(GL_VERTEX_SHADER, vertex_shader);
	GLuint	fs_id = this->CompileShader_(GL_FRAGMENT_SHADER, fragment_shader);
	glAttachShader(this->_shader_obj, vs_id);
	glAttachShader(this->_shader_obj, fs_id);
	glLinkProgram(this->_shader_obj);
	glValidateProgram(this->_shader_obj);
	glDetachShader(this->_shader_obj, vs_id);
	glDeleteShader(vs_id);
	glDetachShader(this->_shader_obj, fs_id);
	glDeleteShader(fs_id);
}

GLuint	Shader::getShaderObj(void) const
{
	return this->_shader_obj;
}

void	Shader::useShader(void) const
{
	glUseProgram(this->_shader_obj);
}


void	Shader::setMat4(const char* name, const glm::mat4& mat) const
{
	GLint	uniMat = glGetUniformLocation(this->_shader_obj, name);
	glUniformMatrix4fv(uniMat, 1, GL_FALSE, glm::value_ptr(mat));
}

void	Shader::setVec3(const char* name, const glm::vec3& vec) const
{
	GLint	uniVec = glGetUniformLocation(this->_shader_obj, name);
	glUniform3fv(uniVec, 1, glm::value_ptr(vec));
}

void	Shader::setMat3(const char* name, const glm::mat3& mat) const
{
	GLint	uniMat = glGetUniformLocation(this->_shader_obj, name);
	glUniformMatrix3fv(uniMat, 1, GL_FALSE, glm::value_ptr(mat));
}
