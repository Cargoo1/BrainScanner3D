/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 17:07:43 by acamargo          #+#    #+#             */
/*   Updated: 2026/11/30 22:32:57 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Render.h"
#include <GLFW/glfw3.h>
#include <vulkan/vulkan.hpp>


int	main()
{
	Render	render;
	try
	{
		render.run();
	} catch(Render::RenderError& e)
	{
		std::cerr << e.what() << '\n';
	}
	while (!glfwWindowShouldClose(render.getWindow()))
	{
		glfwPollEvents();
	}
		return 0;
}
