/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Render.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 14:59:45 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/03 16:07:52 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include "Utils.h"
#include "Object.h"

#ifndef DEBUG
#define DEBUG false
#endif

class	Render
{
public:
	class	RenderError : public std::exception
	{
	public:
		RenderError(const std::string& error_log);
		virtual const char * what() const throw();
	private:
		std::string _error_log;
	};
	Render();
	Render(Render const& other);
	~Render();
	void	init(void);
	GLFWwindow*	getWindow(void);
	void	draw(void);
private:
	/*
	 * GLFW
	 */
	GLFWwindow*	_win;

	//OpenGL
	
	GLuint	_program_obj;
	std::vector<std::string>	_vertex_shaders;
	std::vector<Object>	_objects;
	std::vector<std::string>	_fragment_shaders;


	void	initWindow_(void);
	void	create_shaders_programs_(void);
	void	create_graphics_pipeline_(void);
	GLuint	compile_shader_(GLenum shader_type, const std::string& shader_source) const;
	void	initialize_objects_(void);



	/*
	 * Vulkan
	 */
	//bool								check_if_supported_(std::vector<const char*> const&, std::vector<const char*> const&, bool) const;
	//void								create_vk_instance_(void);
	//void								create_vk_debug_messenger_();
	//vk::Instance						_vk_instance;
	//vk::detail::DispatchLoaderDynamic	_dldi;
	//vk::DebugUtilsMessengerEXT			_debugMessenger;
};
