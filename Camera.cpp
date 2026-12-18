/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Camera.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 14:41:53 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/18 18:51:03 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <Camera.hpp>

Camera::Camera(const glm::vec3& up, const glm::vec3& position) :
			_position(position), _forward_direction(0.f, 0.f, -1.f), _up(up)

{
	this->_World2CameraSpace = glm::lookAt(this->_position,
							this->_position + this->_forward_direction,
							this->_up);
	this->_PerspectiveProjection = glm::perspective(glm::radians(60.f),
									static_cast<GLfloat>(WIN_WIDTH) / static_cast<GLfloat>(WIN_HEIGHT),
									0.1f, 100.f);
}

Camera::Camera(Camera const& other)
{
	this->_position = other._position;
	this->_forward_direction = other._forward_direction;
	this->_up = other._up;
}

Camera::~Camera()
{

}

void	Camera::UpdatePosition(GLfloat speed_frame, e_direction dir, const glm::vec3& right_direction)
{
	switch (dir)
	{
		case FORWARD:
			this->_position = this->_position + this->_forward_direction * speed_frame * 2.f;
			break;
		case BACKWARDS:
			this->_position = this->_position - this->_forward_direction * speed_frame * 2.f;
			break;
		case RIGHT:
			this->_position = this->_position + right_direction * speed_frame * 2.f;
			break;
		case LEFT:
			this->_position = this->_position - right_direction * speed_frame * 2.f;
			break;
		default:
			std::cerr << "Unknow direction\n";
			break;
	}

}

const glm::vec3&	Camera::getUp(void)
{
	return this->_up;
}

const glm::vec3& Camera::getPositon(void)
{
	return this->_position;
}

const glm::vec3& Camera::getForwardDirection(void)
{
	return this->_forward_direction;
}

void	Camera::setUp(const glm::vec3& up)
{
	this->_up = up;
}

void	Camera::setPosition(const glm::vec3& pos)
{
	this->_position = pos;
}

void	Camera::setForwardDir(const glm::vec3& dir)
{
	this->_forward_direction = dir;
}

const glm::mat4&	Camera::getWorld2Camera(void)
{
	return this->_World2CameraSpace;
}

const glm::mat4&	Camera::getPerspectiveP(void)
{
	return this->_PerspectiveProjection;
}

void	Camera::CalculateWorld2CameraSpace(void)
{
	this->_World2CameraSpace = glm::lookAt(this->_position,
							this->_position + this->_forward_direction,
							this->_up);
}
