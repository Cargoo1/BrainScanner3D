/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Scene.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 17:51:35 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/18 20:28:38 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <Model.hpp>
#include <Light.hpp>
#include <Camera.hpp>

class	Scene
{
public:
	Scene(const glm::vec3& camera_up, const glm::vec3& camera_pos);
	Scene(const Scene& other);
	~Scene(void);

	std::vector<Model>&	getModels(void);

	void	addModel(const char* filename);
	void	addLight(const glm::vec3& forward_dir,
			const glm::vec3& pos, const glm::vec3& color);

	Camera&	getCamera(void);

	std::vector<Light>&	getLights(void);

	void	Draw(const Shader& shader);

private:
	std::vector<Model>	_models;
	std::vector<Light>	_lights;
	Camera				_camera;
};
