/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Render.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 14:59:45 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/15 17:17:00 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <Utils.hpp>
#include <Mesh.hpp>
#include <debug_utils.hpp>
#include <Camera.hpp>

#ifdef DEBUG
#else
	#define DEBUG false
#endif


class	Render
{
public:
	Render();
	Render(Render const& other);
	~Render();
	void	init(void);
	GLFWwindow*	getWindow(void);
	void	draw(void);
	void	processInput(float delta_time);
private:
	/*
	 * GLFW
	 */
	GLFWwindow*	_win;

	//OpenGL
	
	GLuint	_program_obj;
	std::vector<std::string>	_vertex_shaders;
	std::vector<Mesh>	_objects;
	std::vector<std::string>	_fragment_shaders;
	Camera		_camera;
	glm::mat4	_scale;
	glm::mat4	_rotationX;
	glm::mat4	_rotationY;
	glm::mat4	_rotationZ;
	glm::mat4	_rotation;
	glm::mat4	_translation;
	glm::mat4	_Object2WorldSpace;
	glm::mat4	_World2CameraSpace;
	glm::mat4	_PerspectiveProjection;


	void	initWindow_(void);
	void	create_shaders_programs_(void);
	void	vertex_transformation_(void);
	void	create_graphics_pipeline_(void);
	GLuint	compile_shader_(GLenum shader_type, const std::string& shader_source) const;
	void	initialize_objects_(void);

};
