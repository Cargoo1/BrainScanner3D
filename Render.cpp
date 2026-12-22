/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Render.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 14:59:36 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/22 17:26:50 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <Render.hpp>

Render::Render() : _win(NULL), _scene(glm::vec3(0.f, 1.f, 0.f), glm::vec3(0.f, 0.f, 2.f))
{
}

Render::~Render()
{
	if (this->_win)
		glfwDestroyWindow(this->_win);
	glfwTerminate();
}

GLFWwindow*	Render::getWindow(void)
{
	return this->_win;
}

void	Render::init()
{
	this->initWindow_();
	this->_scene.addModel("./marching_cubes/test.obj");
	this->_scene.addLight(glm::vec3(0.f, 0.f, -1.f), glm::vec3(0.f, 2.f, -2.f), glm::vec3(0.f, 1.f, 1.f));
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_CULL_FACE);
	glCullFace(GL_BACK);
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

void	Render::draw(void)
{
	glViewport(0, 0, 800, 600);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	try
	{
		Shader	shader("vertex_shader.vert", "fragment_shader.frag");
		this->_scene.Draw(shader);

	}catch(RenderError& e)
	{
		std::cerr << e.what() << '\n';
	}
}

void	Render::processInput(float delta_time)
{
	Camera&		render_camera = this->_scene.getCamera();
	bool		moved = false;
	glm::quat	q;
	double		y_cursor_pos = 0.0;
	double		x_cursor_pos = 0.0;
	glfwGetCursorPos(this->_win, &x_cursor_pos, &y_cursor_pos);
	if (glfwGetMouseButton(this->_win, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS)
	{
		double		delta_x = (x_cursor_pos - this->last_cursor_pos.x) * 0.003f;
		double		delta_y = (y_cursor_pos - this->last_cursor_pos.y) * 0.003f;
		if (!(IS_ZERO(std::fabs(delta_x))) ||
				!(IS_ZERO(std::fabs(delta_y))))
		{
			std::cout << "delta mouse pos : " << delta_x << ", " << delta_y << '\n';
			glm::quat	yaw = glm::angleAxis((float)delta_x, glm::vec3(0.f, 1.f, 0.f));
			glm::quat	pitch = glm::angleAxis((float)delta_y , glm::vec3(1.0f, 0.f, 0.f));
			q = glm::normalize(pitch * yaw);
			this->_scene.getModels()[0].rotate(q);
			moved = true;
		}
	}
	this->last_cursor_pos.x = x_cursor_pos;
	this->last_cursor_pos.y = y_cursor_pos;
	glm::vec3	right_direction = glm::cross(render_camera.getForwardDirection(), render_camera.getUp());
	if (glfwGetKey(this->_win, GLFW_KEY_W) == GLFW_PRESS)
	{
		std::cout << delta_time << '\n';
		render_camera.UpdatePosition(delta_time, Camera::FORWARD, right_direction);
		moved = true;
	}
	if (glfwGetKey(this->_win, GLFW_KEY_S) == GLFW_PRESS)
	{
		render_camera.UpdatePosition(delta_time, Camera::BACKWARDS, right_direction);
		moved = true;
	}
	if (glfwGetKey(this->_win, GLFW_KEY_A) == GLFW_PRESS)
	{
		render_camera.UpdatePosition(delta_time, Camera::LEFT, right_direction);
		moved = true;
	}
	if (glfwGetKey(this->_win, GLFW_KEY_D) == GLFW_PRESS)
	{
		render_camera.UpdatePosition(delta_time, Camera::RIGHT, right_direction);
		moved = true;
	}
	if (moved)
	{
		this->_scene.getModels()[0].CalculateModelM();
		this->_scene.getModels()[0].CalculateModelNormalM();
		render_camera.CalculateWorld2CameraSpace();
	}
}

