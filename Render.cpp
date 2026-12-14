/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Render.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 14:59:36 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/14 18:11:31 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <Render.hpp>

Render::Render() : _win(NULL), _program_obj(0), _camera(glm::vec3(0.f, 1.f, 0.f),
					glm::vec3(0.f, 0.f, 2.f)), _scale(1.f), _rotationX(1.f),
					_rotationY(1.f), _rotationZ(1.f), _rotation(1.f), _translation(1.f)
{
}

Render::~Render()
{
	// DELETE BUFFERS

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
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_CULL_FACE);
	glCullFace(GL_BACK);
	this->vertex_transformation_();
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
	this->_win = glfwCreateWindow(WIN_WIDTH, WIN_HEIGHT, "test", NULL, NULL);
	if (!this->_win)
		throw RenderError("Failed creating window");
	glfwMakeContextCurrent(this->_win);
	//glfwSetInputMode(this->_win, GLFW_CURSOR, GLFW_CURSOR_HIDDEN);
	//glfwSetInputMode(this->_win, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	glfwSetCursorPos(this->_win, (double)WIN_WIDTH / 2.0, (double)WIN_HEIGHT / 2.0);
}

void	Render::initialize_objects_(void)
{
	//Generating VBO
	Object	triangle;
	std::vector<GLfloat> vertex_attribs = {
								   // X , Y , Z
								   -0.5, -0.5f, 0.5f,  1.0f, 0.f, 0.f, // Position Color
								   0.5f, -0.5f, 0.5f, 0.0f, 1.0f, 0.0f,
								   0.5f, 0.5f, 0.5f,	0.f, 0.f, 1.0f,
								   -0.5f, 0.5f, 0.5f, 0.f, 0.f, 1.0f,

								   -0.5f, -0.5f, -0.5f, 0.0f, 1.0f, 0.0f, // 4
								   -0.5, -0.5f, 0.5f,  1.0f, 0.f, 0.f, // Position Color // 5
								   -0.5f, 0.5f, -0.5f,	0.f, 0.f, 1.0f, // 6
								   -0.5f, 0.5f, 0.5f, 0.f, 0.f, 1.0f, // 7

								   0.5, -0.5f, 0.5f,  1.0f, 0.f, 0.f, // Position Color 8
								   0.5f, -0.5f, -0.5f, 0.0f, 1.0f, 0.0f,
								   0.5f, 0.5f, 0.5f, 0.f, 0.f, 1.0f,
								   0.5f, 0.5f, -0.5f,	0.f, 0.f, 1.0f,

								   -0.5, -0.5f, -0.5f,  1.0f, 0.f, 0.f, // Position Color
								   0.5f, -0.5f, -0.5f, 0.0f, 1.0f, 0.0f,
								   -0.5f, 0.5f, -0.5f, 0.f, 0.f, 1.0f,
								   0.5f, 0.5f, -0.5f,	0.f, 0.f, 1.0f,

								   -0.5f, 0.5f, 0.5f,  1.0f, 0.f, 0.f, // Position Color
								   0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f,
								   -0.5f, 0.5f, -0.5f,	0.f, 0.f, 1.0f,
								   0.5f, 0.5f, -0.5f, 0.f, 0.f, 1.0f,

								   -0.5, -0.5f, 0.5f,  1.0f, 0.f, 0.f, // Position Color
								   0.5f, -0.5f, 0.5f, 0.0f, 1.0f, 0.0f,
								   -0.5f, -0.5f, -0.5f,	0.f, 0.f, 1.0f,
								   0.5f, -0.5f, -0.5f, 0.f, 0.f, 1.0f,
								   };
	std::vector<GLuint>	indices = {
									// Face 0 (e.g., Front)
									0, 1, 2, 2, 3, 0,
									// Face 1 (e.g., left)
									4, 5, 6, 6, 5, 7,
									// Face 2 (e.g., right)
									8, 9, 10, 10, 9, 11,
									// Face 3 (e.g., back)
									13, 12, 14, 14, 15, 13,
									// Face 4 (e.g., Top)
									16, 17, 18, 18, 17, 19, 
									// Face 5 (e.g., Bottom)
									21, 20, 22, 22, 23, 21
								  };
	triangle.create_vao(1);
	triangle.create_vbo(1);
	triangle.create_ebo(1);
	GLCHECK(triangle.set_vbo_data(triangle.getVBO()[0],
						triangle.getVAO()[0],
						vertex_attribs.data(),
						vertex_attribs.size() * sizeof(GLfloat),
						GL_STATIC_DRAW);)
	triangle.set_ebo_data(triangle.getEOB()[0],
						triangle.getVAO()[0],
						indices.data(),
						indices.size() * sizeof(GLuint),
						GL_STATIC_DRAW);
	triangle.set_vertex_attrib(triangle.getVAO()[0],
							triangle.getVBO()[0],
							0, 3, GL_FLOAT, GL_FALSE,
							6 * sizeof(GLfloat), (void*)0);
	triangle.set_vertex_attrib(triangle.getVAO()[0],
						triangle.getVBO()[0],
							1, 3, GL_FLOAT, GL_FALSE,
							6 * sizeof(GLfloat), (void*)(3 * sizeof(GLfloat)));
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

void	Render::vertex_transformation_(void)
{
	// Object space to World Space
	this->_rotationY = glm::rotate(glm::mat4(1.f), glm::radians(0.f),
						glm::vec3(0.f, 1.f, 0.f));
	this->_translation = glm::translate(glm::mat4(1.f),
						glm::vec3(0.f, 0.f, -3.f));
	this->_Object2WorldSpace = this->_translation * this->_scale * this->_rotationZ * this->_rotationY * this->_rotationX;
	// World Space to Camera Space
	this->_World2CameraSpace = glm::lookAt(this->_camera.getPositon(), this->_camera.getPositon() + this->_camera.getForwardDirection(),
									this->_camera.getUp());
	// Camera Space 2 Clip Space
	this->_PerspectiveProjection = glm::perspective(glm::radians(45.f),
									800.f / 600.f, 1.f, 100.f);
}

void	Render::draw(void)
{
	glViewport(0, 0, 800, 600);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glUseProgram(this->_program_obj);
	GLint uniObj2World = glGetUniformLocation(this->_program_obj, "Obj2World");
	glUniformMatrix4fv(uniObj2World, 1, GL_FALSE, glm::value_ptr(this->_Object2WorldSpace));
	GLint uniWorld2Camera = glGetUniformLocation(this->_program_obj, "World2Camera");
	glUniformMatrix4fv(uniWorld2Camera, 1, GL_FALSE, glm::value_ptr(this->_World2CameraSpace));
	GLint uniPerspectiveP = glGetUniformLocation(this->_program_obj, "PerspectiveP");
	glUniformMatrix4fv(uniPerspectiveP, 1, GL_FALSE, glm::value_ptr(this->_PerspectiveProjection));
	glBindVertexArray(this->_objects[0].getVAO()[0]);
	glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, nullptr);
}

void	Render::processInput(float delta_time)
{
	Camera&		render_camera = this->_camera;
	bool		moved = false;
	glm::mat4	rotation(1.f);
	double		y_cursor_pos = 0.0;
	double		x_cursor_pos = 0.0;
	glfwGetCursorPos(this->_win, &x_cursor_pos, &y_cursor_pos);
	if (glfwGetMouseButton(this->_win, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS)
	{
		double		delta_x = (x_cursor_pos - render_camera.getLastCursorPos().x) * 0.003f;
		double		delta_y = (y_cursor_pos - render_camera.getLastCursorPos().y) * 0.003f;
		if (!(IS_ZERO(std::fabs(delta_x))) ||
				!(IS_ZERO(std::fabs(delta_y))))
		{
			std::cout << "delta mouse pos : " << delta_x << ", " << delta_y << '\n';
			glm::quat	yaw = glm::angleAxis((float)delta_x, glm::vec3(0.f, 1.f, 0.f));
			glm::quat	pitch = glm::angleAxis((float)delta_y , glm::vec3(1.0f, 0.f, 0.f));
			glm::quat	q = glm::normalize(pitch * yaw);
			rotation = glm::mat4_cast(q);
			this->_rotation = rotation * this->_rotation;
			moved = true;
		}

	}
	render_camera.setLastCursorPos(glm::vec2(x_cursor_pos, y_cursor_pos));
	if (glfwGetKey(this->_win, GLFW_KEY_W) == GLFW_PRESS)
	{
		std::cout << delta_time << '\n';
		this->_camera.UpdatePosition(delta_time, Camera::FORWARD, render_camera.getRightDirection());
		moved = true;
	}
	if (glfwGetKey(this->_win, GLFW_KEY_S) == GLFW_PRESS)
	{
		this->_camera.UpdatePosition(delta_time, Camera::BACKWARDS, render_camera.getRightDirection());
		moved = true;
	}
	if (glfwGetKey(this->_win, GLFW_KEY_A) == GLFW_PRESS)
	{
		this->_camera.UpdatePosition(delta_time, Camera::LEFT, render_camera.getRightDirection());
		moved = true;
	}
	if (glfwGetKey(this->_win, GLFW_KEY_D) == GLFW_PRESS)
	{
		this->_camera.UpdatePosition(delta_time, Camera::RIGHT, render_camera.getRightDirection());
		moved = true;
	}
	if (moved)
	{
		this->_Object2WorldSpace = this->_translation * this->_scale * this->_rotation;
		this->_World2CameraSpace = glm::lookAt(render_camera.getPositon(), render_camera.getPositon() + render_camera.getForwardDirection(), render_camera.getUp());
	}
}

