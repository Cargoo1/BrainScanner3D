/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Render.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 14:59:36 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/04 16:34:02 by acamargo         ###   ########.fr       */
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

Render::RenderError::RenderError(const std::string& error_log)
{
	this->_error_log = error_log;
}

const char*	Render::RenderError::what() const throw()
{
	return this->_error_log.c_str();
}

GLFWwindow*	Render::getWindow(void)
{
	return this->_win;
}

void	Render::init()
{
	this->initWindow_();
	this->initialize_objects_();
	this->create_graphics_pipeline_();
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
	Object	triangle;
	GLfloat	vertex_attribs[18] = {-0.5, 0.f, 0.f, 1.0f, 0.f, 0.f,
							0.5f, 0.f, 0.f, 0.0f, 1.f, 0.0f,
							0.f, 0.5f, 0.f, 0.f, 0.f, 1.0f};
//	GLfloat	color[9] = {1.0f, 0.f, 0.f, 0.0f, 1.0f, 0.f, 0.f, 0.0f, 1.0f};
	triangle.create_vao(1);
	triangle.create_vbo(1);
	triangle.set_vbo_data(triangle.getBufferObjs()[0], triangle.getVertexArrays()[0], &vertex_attribs, 18 * sizeof(GLfloat), GL_STATIC_DRAW);
	triangle.set_vertex_attrib(triangle.getVertexArrays()[0], triangle.getBufferObjs()[0],
							0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (void*)0);
	triangle.set_vertex_attrib(triangle.getVertexArrays()[0], triangle.getBufferObjs()[0],
							1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (void*)(3 * sizeof(GLfloat)));
	this->_objects.push_back(triangle);
}

GLuint	Render::compile_shader_(GLenum shader_type, const std::string& shader_source) const
{
	GLuint	shader_id = 0;
	if (shader_type == GL_VERTEX_SHADER)
		shader_id = glCreateShader(shader_type);
	else if (shader_type == GL_FRAGMENT_SHADER)
		shader_id = glCreateShader(shader_type);
	if (shader_id == 0)
		throw Render::RenderError("Could not compile the shader");
	const char* src = shader_source.c_str();
	glShaderSource(shader_id,
					1,
					&src,
					nullptr);
	glCompileShader(shader_id);
	GLint	status = 0;
	glGetShaderiv(shader_id, GL_COMPILE_STATUS, &status);
	if (status == GL_FALSE)
	{
		std::string	error_log;
		GLsizei	log_length = 0;
		glGetShaderiv(shader_id, GL_INFO_LOG_LENGTH, &log_length);
		error_log.reserve(static_cast<std::size_t>(log_length));
		error_log.resize(static_cast<std::size_t>(log_length));
		glGetShaderInfoLog(shader_id, error_log.size(), &log_length, error_log.data());
		error_log = "Error : " + error_log;
		glDeleteShader(shader_id);
		throw RenderError(error_log);
	}
	return shader_id;
}

void	Render::create_shaders_programs_(void)
{
	for (std::size_t i = 0; i < this->_vertex_shaders.size() && i < this->_fragment_shaders.size(); ++i)
	{
		std::ifstream	vs_file(this->_vertex_shaders[i]);
		std::ifstream	fs_file(this->_fragment_shaders[i]);
		if (!vs_file.is_open())
			throw RenderError("Error: Could not open vertex shader file");
		if (!fs_file.is_open())
			throw RenderError("Error: Could not open fragment shader file");

		std::stringstream	vs_data;
		std::stringstream	fs_data;
		vs_data << vs_file.rdbuf();
		fs_data << fs_file.rdbuf();
		std::string	vertex_shader(vs_data.str());
		std::string	fragment_shader(fs_data.str());
		GLuint	vs_id = this->compile_shader_(GL_VERTEX_SHADER, vertex_shader);
		GLuint	fs_id = this->compile_shader_(GL_FRAGMENT_SHADER, fragment_shader);
		glAttachShader(this->_program_obj, vs_id);
		glAttachShader(this->_program_obj, fs_id);
		glLinkProgram(this->_program_obj);
		glValidateProgram(this->_program_obj);
		glDetachShader(this->_program_obj, vs_id);
		glDeleteShader(vs_id);
		glDetachShader(this->_program_obj, fs_id);
		glDeleteShader(fs_id);
	}
}

void	Render::create_graphics_pipeline_(void)
{
	this->_vertex_shaders.push_back("triangle_shader.vert");
	this->_fragment_shaders.push_back("triangle_fragment_shader.frag");
	this->_program_obj = glCreateProgram();
	if (!this->_program_obj)
		throw RenderError("Could not create program object");
	this->create_shaders_programs_();
}

void	Render::draw(void)
{
	glViewport(0, 0, 800, 600);
	glClear(GL_COLOR_BUFFER_BIT);
	glBindVertexArray(this->_objects[0].getVertexArrays()[0]);
	glUseProgram(this->_program_obj);
	glDrawArrays(GL_TRIANGLES, 0, 3);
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
