/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Render.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 14:59:36 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/02 17:53:13 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Render.h"

Render::Render() : _win(NULL)
{
}

Render::~Render()
{
	if (this->_win)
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
	try
	{
		this->initWindow_();
		this->initialize_objects_();
	}catch (std::exception& e)
	{
		std::cerr << e.what() << '\n';
	}
}

void	Render::initWindow_()
{
#ifdef GLFW_PLATFORM
	glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_X11);
#endif
	if (glfwInit() != GLFW_TRUE)
		throw RenderError("Failed initialazing glfw");
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
	glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
	this->_win = glfwCreateWindow(800, 600, "test", NULL, NULL);
	if (!this->_win)
		throw RenderError("Failed creating window");
	glfwMakeContextCurrent(this->_win);
}

void	Render::initialize_objects_(void)
{
	//Generating VBO
	
	VertexBufferObj	vbo;
	VertexArrayObj	vao;
	GLfloat	vertices[9] = {-0.5, 0.f, 0.f, 0.5f, 0.f, 0.f, 0.f, 0.5f, 0.f};
	vbo.getObjData().insert(vbo.getObjData().begin(), vertices, vertices + 9);
	glGenBuffers(1, &vbo.getId());
	glBindBuffer(GL_ARRAY_BUFFER, vbo.getId());
	glBufferData(GL_ARRAY_BUFFER,
				vbo.getObjData().size() * sizeof(GLfloat),
				vbo.getObjData().data(),
				GL_STATIC_DRAW);
	glGenVertexArrays(1, &vao.getId());
	glBindVertexArray(vao.getId());
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, nullptr);




	/*
	try
	{
		this->create_vk_instance_();
		if (DEBUG)
	j		this->create_vk_debug_messenger_();
	}catch (std::exception& e)
	{
		std::cerr << e.what() << '\n';
	}
	*/
}

/*

void	Render::create_vk_instance_(void)
{
	uint32_t	version_api;
	vkEnumerateInstanceVersion(&version_api);
	version_api &= ~(0xFFFU);
	vk::ApplicationInfo	app_info("Vulkan", version_api, "no engine", version_api, version_api);
	 //	Creating the extensions that GLFW needs to work with vulkan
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
	if (!this->check_if_supported_(extensions, validation_layers, DEBUG))
		throw Render::RenderError("Error: Extension or Validation Layer not supported");
	extensions.push_back(vk::EXTDebugUtilsExtensionName);
	 //Creating the vulkan instance
	vk::InstanceCreateInfo	instance_info(vk::InstanceCreateFlags(),
											&app_info,
											static_cast<uint32_t>(validation_layers.size()), validation_layers.data(),
											static_cast<uint32_t>(extensions.size()), extensions.data());
	this->_vk_instance = vk::createInstance(instance_info);
	this->_dldi = vk::detail::DispatchLoaderDynamic(this->_vk_instance, vkGetInstanceProcAddr);
}

VKAPI_ATTR vk::Bool32 VKAPI_CALL debugCallback(
		vk::DebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
		vk::DebugUtilsMessageTypeFlagsEXT messageType,
		const vk::DebugUtilsMessengerCallbackDataEXT* pCallbackData,
		void* pUserData)
{
	(void)pUserData;
	if (messageSeverity | (vk::DebugUtilsMessageSeverityFlagBitsEXT::eError & vk::DebugUtilsMessageSeverityFlagBitsEXT::eWarning))
		std::cerr << "validation layer: " << vk::to_string(messageType) << " message: " << pCallbackData->pMessage << '\n';
	return vk::False;
}

void	Render::create_vk_debug_messenger_(void)
{
	vk::DebugUtilsMessengerCreateInfoEXT	create_info(
			vk::DebugUtilsMessengerCreateFlagsEXT(),
			vk::DebugUtilsMessageSeverityFlagBitsEXT::eWarning | vk::DebugUtilsMessageSeverityFlagBitsEXT::eError,
			vk::DebugUtilsMessageTypeFlagBitsEXT::eGeneral | vk::DebugUtilsMessageTypeFlagBitsEXT::eValidation | vk::DebugUtilsMessageTypeFlagBitsEXT::ePerformance,
			debugCallback,
			nullptr
			);
	this->_debugMessenger = this->_vk_instance.createDebugUtilsMessengerEXT(create_info, nullptr, this->_dldi);
}

bool	Render::check_if_supported_(std::vector<const char*> const& extensions,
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
*/
