/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Camera.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 14:22:51 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/11 22:29:09 by acamargo         ###   ########.fr       */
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

	const glm::vec3& getUp(void);
	const glm::vec3& getPositon(void);
	const glm::vec3& getForwardDirection(void);
	const glm::vec2& getCurrentCursorPos(void);
	const glm::vec2& getLastCursorPos(void);
	const glm::vec3& getRightDirection(void);


	void	setRightDirection(const glm::vec3& right_dir);
	void	setLastCursorPos(const glm::vec2& pos);
	void	setUp(const glm::vec3& up);
	void	setPosition(const glm::vec3& pos);
	void	setForwardDir(const glm::vec3& dir);

	void	UpdatePosition(GLfloat speed_frame, e_direction dir, const glm::vec3& right_direction);
	void	UpdateDirection();

private:
	glm::vec3	_position;
	glm::vec3	_forward_direction;
	glm::vec3	_right_direction;
	glm::vec3	_up;
	glm::vec2	_last_cursor_pos;
};
