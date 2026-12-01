/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Render.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 14:59:45 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/01 16:24:28 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include "Utils.h"

#ifndef DEBUG
#define DEBUG false
#endif

class	Render
{
public:
	class	RenderError : public std::exception
	{
	public:
		RenderError(const char* error);
		virtual const char * what() const throw();
	private:
		const char*	_error;
	};
	Render();
	Render(Render const& other);
	~Render();
	void	run(void);
	GLFWwindow*	getWindow(void);
private:
	/*
	 * GLFW
	 */
	GLFWwindow*							_win;

	/*
	 * Vulkan
	 */
	void								_initWindow(void);
	bool								check_if_supported_(std::vector<const char*> const&, std::vector<const char*> const&, bool) const;
	void								initVk_(void);
	void								create_vk_instance_(void);
	void								create_vk_debug_messenger_();
	vk::Instance						_vk_instance;
	vk::detail::DispatchLoaderDynamic	_dldi;
	vk::DebugUtilsMessengerEXT			_debugMessenger;
};
