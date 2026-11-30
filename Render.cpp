/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Render.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 14:59:36 by acamargo          #+#    #+#             */
/*   Updated: 2026/11/30 23:59:09 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Render.h"

Render::Render()
{

}

Render::~Render()
{
	this->_vk_instance.destroy();
	glfwDestroyWindow(this->_win);
	glfwTerminate();
}

Render::RenderError::RenderError(const char* error)
{
	this->_error = error;
}

const char*	Render::RenderError::what() const throw()
{
	return this->_error;
}

GLFWwindow*	Render::getWindow(void)
{
	return this->_win;
}

void	Render::run()
{
	this->_initWindow();
	this->_initVk();
}

void	Render::_initWindow()
{
#ifdef GLFW_PLATFORM
	glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_X11);
#endif
	if (glfwInit() != GLFW_TRUE)
		throw RenderError("Failed initialazing glfw");
	glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
	glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
	this->_win = glfwCreateWindow(800, 600, "test", NULL, NULL);
	if (!this->_win)
		throw RenderError("Failed creating window");
}

void	Render::_initVk(void)
{
	try
	{
		this->_create_vk_instance();
		this->_dldi = vk::detail::DispatchLoaderDynamic(this->_vk_instance, vkGetInstanceProcAddr);
	}catch (std::exception& e)
	{

	}
}

void	Render::_create_vk_instance(void)
{
	uint32_t	version_api;
	vkEnumerateInstanceVersion(&version_api);
	version_api &= ~(0xFFFU);
	vk::ApplicationInfo	app_info("Vulkan", version_api, "no engine", version_api, version_api);
	/*
	 *	Creating the extensions that GLFW needs to work with vulkan
	 */
	uint32_t	glfw_extension_count = 0;
	const char**	glfw_extensions = glfwGetRequiredInstanceExtensions(&glfw_extension_count);
	std::vector<const char*>	extensions(glfw_extensions, glfw_extensions + glfw_extension_count);
	if (DEBUG)
	{
		for (const char* name : extensions)
			std::cout << "glfw vulkan extensions: " << name << '\n';
	}
	std::vector<const char*>	validation_layers;
	validation_layers.push_back("VK_LAYER_KHRONOS_validation");
	if (!this->_check_if_supported(extensions, validation_layers, DEBUG))
		throw Render::RenderError("Error: Extension or Validation Layer not supported");
	/*
	 * Creating the vulkan instance
	 */
	vk::InstanceCreateInfo	instance_info(vk::InstanceCreateFlags(),
											&app_info,
											static_cast<uint32_t>(validation_layers.size()), validation_layers.data(),
											static_cast<uint32_t>(extensions.size()), extensions.data());
	this->_vk_instance = vk::createInstance(instance_info);
}

VKAPI_ATTR VkBool32 VKAPI_CALL debugCallback(
		vk::DebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
		vk::DebugUtilsMessageTypeFlagsEXT messageType,
		const vk::DebugUtilsMessengerCallbackDataEXT* pCallbackData,
		void* pUserData)
{
	(void)pUserData;
	(void)messageSeverity;
	(void)messageType;
	std::cerr << "validation layer: " << pCallbackData->pMessage << '\n';
	return VK_FALSE;
}

void	Render::_create_vk_debug_msg(void)
{
	vk::DebugUtilsMessengerCreateInfoEXT	create_info(
			vk::DebugUtilsMessengerCreateFlagsEXT(),
			vk::DebugUtilsMessageSeverityFlagBitsEXT::eVerbose | vk::DebugUtilsMessageSeverityFlagBitsEXT::eWarning | vk::DebugUtilsMessageSeverityFlagBitsEXT::eError,
			vk::DebugUtilsMessageTypeFlagBitsEXT::eGeneral | vk::DebugUtilsMessageTypeFlagBitsEXT::eValidation | vk::DebugUtilsMessageTypeFlagBitsEXT::ePerformance,
			debugCallback,
			nullptr
			);

}

bool	Render::_check_if_supported(std::vector<const char*> const& extensions,
									std::vector<const char*> const& validation_layers,
									bool debug) const
{
	std::vector<vk::ExtensionProperties>	vulkan_extensions = vk::enumerateInstanceExtensionProperties();
	if (debug)
	{
		for (vk::ExtensionProperties ext : vulkan_extensions)
			std::cout << ext.extensionName << '\n';
	}
	for (const char* ext : extensions)
	{
		bool	found = false;
		for (vk::ExtensionProperties vk_ext : vulkan_extensions)
		{
			if (std::strcmp(ext, vk_ext.extensionName) == 0)
				found = true;
		}
		if (!found)
			return false;
	}
	std::vector<vk::LayerProperties>	supp_layers = vk::enumerateInstanceLayerProperties();
	if (debug)
	{
		for (vk::LayerProperties layer : supp_layers)
			std::cout << layer.layerName << "\n";
	}
	for (const char* layer : validation_layers)
	{
		bool	found = false;
		for (vk::LayerProperties supp_layer : supp_layers)

		{
			if (std::strcmp(layer, supp_layer.layerName) == 0)
				found = true;
		}
		if (!found)
			return false;
	}
	return true;
}
