/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Light.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 19:08:31 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/18 20:25:18 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <Utils.hpp>

class	Light
{
public:
	Light(const glm::vec3& forward_dir, const glm::vec3& pos, const glm::vec3& color);
	Light(const Light& other);
	~Light(void);

	const glm::vec3&	getForwardDir(void);
	const glm::vec3&	getPos(void);
	const glm::vec3&	getColor(void);

private:
	glm::vec3	_pos;
	glm::vec3	_forward_dir;
	glm::vec3	_color;
};
