/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Model.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 15:12:52 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/19 20:41:26 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <Model.hpp>

#define TINYOBJLOADER_IMPLEMENTATION

#include <tiny_obj_loader.h>


Model::Model(const char* filename) : _rotation(1.f),
									_translation(1.f),
									_scaling(1.f),
									_ModelM(1.f)
{
	LoadModelFromFile_(filename);
	CalculateModelM();
	CalculateModelNormalM();
}

Model::Model(const Model& other) : _meshes(other._meshes)
{
}

Model::~Model(void)
{

}

void	Model::LoadModelFromFile_(const char* filename)
{
	tinyobj::attrib_t	attribs;
	std::vector<tinyobj::material_t>	materials;
	std::vector<tinyobj::shape_t>	shapes;
	std::string		warning, error;

	if (!tinyobj::LoadObj(&attribs, &shapes, &materials, &warning, &error, filename))
	{
		std::cerr << "Warning: " << warning << "\nErrors: " << error << '\n';
		throw RenderError("Error: Could not load a model from a file");
	}
	for (tinyobj::shape_t& temp_shape : shapes)
	{
		std::vector<Vertex>		vertexs;
		for (std::vector<tinyobj::index_t>::iterator it = temp_shape.mesh.indices.begin(); it != temp_shape.mesh.indices.end(); )
		{
			glm::vec3	pos(0.f);
			glm::vec3	normal(0.f);
			glm::vec2	texture(0.f);
			pos = {attribs.vertices[3 * it->vertex_index],
							attribs.vertices[3 * it->vertex_index + 1],
							attribs.vertices[3 * it->vertex_index + 2]};
			if (attribs.normals.empty())
			{
				std::size_t i = 0;
				glm::vec3	pos2[2];
				for (i = 1; i < 3 && it + i  != temp_shape.mesh.indices.end(); ++i)
				{
					pos2[i - 1] = {
						attribs.vertices[3 * (it + i)->vertex_index],
						attribs.vertices[3 * (it + i)->vertex_index + 1],
						attribs.vertices[3 * (it + i)->vertex_index + 2]
					};
				}
				normal = glm::normalize(glm::cross(pos2[0] - pos, pos2[1] - pos));
				for (i = 0; i < 3 && it + i != temp_shape.mesh.indices.end(); ++i)
				{
					if ((it + i)->texcoord_index >= 0)
					{
						texture = {attribs.texcoords[2 * (it + i)->texcoord_index],
							attribs.texcoords[2 * (it + i)->texcoord_index + 1]};
					}
					if (!i)
						vertexs.push_back(Vertex{pos, normal, texture, glm::vec3(1.f, 1.f, 1.f)});
					else
						vertexs.push_back(Vertex{pos2[i - 1], normal, texture, glm::vec3(1.f, 1.f, 1.f)});
				}
				it += i;
			}
			else if (it->normal_index >= 0)
			{
				normal = {attribs.normals[3 * it->normal_index],
						attribs.normals[3 * it->normal_index + 1],
						attribs.normals[3 * it->normal_index + 2]};
				if (it->texcoord_index >= 0)
				{
					texture = {attribs.texcoords[2 * it->texcoord_index],
						attribs.texcoords[2 * it->texcoord_index + 1]};
				}
				vertexs.push_back(Vertex{pos, normal, texture, glm::vec3(1.f, 0.f, 0.f)});
				it += 1;
			}
		}
		this->_meshes.emplace_back(vertexs);
	}
}

void	Model::Draw()
{
	for (Mesh& tmp_mesh : this->_meshes)
		tmp_mesh.Draw();
}

void	Model::rotate(const glm::quat& q)
{
	this->_rotation = glm::mat4_cast(q) * this->_rotation;
}

void	Model::scale(const glm::vec3& scale)
{
	this->_scaling = glm::scale(this->_scaling, scale);
}

void	Model::translate(const glm::vec3& traslation)
{
	this->_translation = glm::translate(this->_translation, traslation);
}

void	Model::CalculateModelM(void)
{
	this->_ModelM = this->_translation * this->_scaling * this->_rotation;
}

void	Model::CalculateModelNormalM(void)
{
	this->_ModelNormalM = glm::mat3(glm::transpose(glm::inverse(this->_ModelM)));
}

glm::mat4&	Model::getModelM(void)
{
	return this->_ModelM;
}

glm::mat3&	Model::getModelNormalM(void)
{
	return this->_ModelNormalM;
}
