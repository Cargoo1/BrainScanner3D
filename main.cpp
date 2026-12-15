/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 17:07:43 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/15 16:56:44 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./includes/Render.hpp"

#define TINYOBJ_LOADER_C_IMPLEMENTATION

#include <tiny_obj_loader.h>


#include <GLFW/glfw3.h>


int	main()
{
	Render	render;
	try
	{
		render.init();
	} catch(Render::RenderError& e)
	{
		std::cerr << e.what() << '\n';
		return 1;
	}
	float	last_time = 0.f;
	while (!glfwWindowShouldClose(render.getWindow()))
	{
		float current_time = glfwGetTime();
		render.processInput(current_time - last_time);
		last_time = current_time;
		render.draw();
		glfwPollEvents();
		glfwSwapBuffers(render.getWindow());
	}
		return 0;
}
