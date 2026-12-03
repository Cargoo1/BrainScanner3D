/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 17:07:43 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/03 12:29:40 by acamargo         ###   ########.fr       */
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
		render.draw();
		glfwSwapBuffers(render.getWindow());
		glfwPollEvents();
	}
		return 0;
}
