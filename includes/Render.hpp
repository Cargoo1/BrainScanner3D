/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Render.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 14:59:45 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/18 18:39:53 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <Utils.hpp>
#include <debug_utils.hpp>
#include <Scene.hpp>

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

	glm::vec2	last_cursor_pos;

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
	
	Scene				_scene;
	std::vector<Shader>	_shaders;


	void	initWindow_(void);
};
