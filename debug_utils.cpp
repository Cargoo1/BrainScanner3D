/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   debug_utils.cpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 17:26:26 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/11 14:39:12 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <debug_utils.hpp>

void	gl_print_error(const char* fn_name, int line)
{
	while (GLenum error = glGetError())
	{
		std::cerr << "OpenGL error: " <<
		error << "\tFunction: " << fn_name <<
		"\tLine: " << line << '\n';
		return;
	}
}
