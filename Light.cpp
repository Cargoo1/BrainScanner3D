/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Light.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 19:08:21 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/18 20:47:40 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <Light.hpp>

Light::Light(const glm::vec3& forward_dir,
			const glm::vec3& pos, const glm::vec3& color) :
			_pos(pos), _forward_dir(forward_dir), _color(color)
{

}

Light::Light(const Light& other) :
			_pos(other._pos), _forward_dir(other._forward_dir),
			_color(other._color)
{

}

Light::~Light(void)
{

}

const glm::vec3&	Light::getForwardDir(void)
{
	return this->_forward_dir;
}

const glm::vec3&	Light::getPos(void)
{
	return this->_pos;
}

const glm::vec3&	Light::getColor(void)
{
	return this->_color;
}
