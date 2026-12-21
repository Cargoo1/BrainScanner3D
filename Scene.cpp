/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Scene.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 18:10:14 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/21 21:42:36 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <Scene.hpp>

Scene::Scene(const glm::vec3& up, const glm::vec3& position) :
				_camera(up, position)
{

}

Scene::Scene(const Scene& other) :
				_camera(other._camera)
{

}

Scene::~Scene(void)
{

}

std::vector<Model>&	Scene::getModels(void)
{
	return this->_models;
}

void	Scene::addModel(const char* filename)
{
	Model& model = this->_models.emplace_back(filename);
	model.scale(glm::vec3(1.f, 1.f, 1.f));
	model.translate(glm::vec3(0.f, -0.2f, -5.f));
	model.CalculateModelM();
}

Camera&	Scene::getCamera(void)
{
	return this->_camera;
}

void	Scene::Draw(const Shader& shader)
{
	for (Model& model : this->_models)
	{
		shader.useShader();
		shader.setMat4("ModelM", model.getModelM());
		shader.setMat3("ModelNM", model.getModelNormalM());
		shader.setMat4("World2Camera", this->_camera.getWorld2Camera());
		shader.setMat4("PerspectiveP", this->_camera.getPerspectiveP());
		shader.setVec3("light_color", this->_lights[0].getColor());
		shader.setVec3("light_pos", this->_lights[0].getPos());
		model.Draw();
	}
}

std::vector<Light>&	Scene::getLights(void)
{
	return this->_lights;
}

void	Scene::addLight(const glm::vec3& forward_dir,
		const glm::vec3& pos, const glm::vec3& color)
{
	this->_lights.emplace_back(forward_dir, pos, color);
}
