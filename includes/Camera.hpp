/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Camera.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 14:22:51 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/18 18:50:25 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <Utils.hpp>

class Camera
{
public:
	typedef enum
	{
		FORWARD,
		BACKWARDS,
		RIGHT,
		LEFT
	}	e_direction;
	Camera(const glm::vec3& up, const glm::vec3& position);
	Camera(Camera const& other);
	~Camera();

	const glm::vec3&	getUp(void);
	const glm::vec3&	getPositon(void);
	const glm::vec3&	getForwardDirection(void);
	const glm::mat4&	getWorld2Camera(void);
	const glm::mat4&	getPerspectiveP(void);


	void	setRightDirection(const glm::vec3& right_dir);
	void	setLastCursorPos(const glm::vec2& pos);
	void	setUp(const glm::vec3& up);
	void	setPosition(const glm::vec3& pos);
	void	setForwardDir(const glm::vec3& dir);

	void	UpdatePosition(GLfloat speed_frame, e_direction dir, const glm::vec3& right_direction);
	void	UpdateDirection();
	void	CalculateWorld2CameraSpace(void);

private:
	glm::vec3	_position;
	glm::vec3	_forward_direction;
	glm::vec3	_up;
	glm::mat4	_World2CameraSpace;
	glm::mat4	_PerspectiveProjection;
};
