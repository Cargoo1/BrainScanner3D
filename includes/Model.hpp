/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Model.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 13:55:13 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/18 21:08:57 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <Shader.hpp>

#include <Mesh.hpp>

class	Model
{
public:
	Model(const char* filename);
	Model(const Model& other);
	~Model(void);

	void Draw();

	void	rotate(const glm::quat& rotation);
	void	scale(const glm::vec3& scale);
	void	translate(const glm::vec3& traslation);
	glm::mat4&	getObj2World(void);

	void	CalculateObj2World(void);

private:
	void	LoadModelFromFile_(const char* filename);
	std::vector<Mesh>	_meshes;
	glm::mat4			_rotation;
	glm::mat4			_translation;
	glm::mat4			_scaling;
	glm::mat4			_Obj2World;
};
