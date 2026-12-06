/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 17:07:43 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/06 21:17:23 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Render.h"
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
	while (!glfwWindowShouldClose(render.getWindow()))
	{
		render.processInput();
		render.draw();
		glfwPollEvents();
		glfwSwapBuffers(render.getWindow());
	}
		return 0;
}
