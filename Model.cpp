/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Model.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 15:12:52 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/17 15:16:19 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <Model.hpp>

#define TINYOBJ_LOADER_C_IMPLEMENTATION

#include <tiny_obj_loader.h>


Model::Model(const char* filename)
{
	LoadModelFromFile_(filename);
}

Model::Model(const Model& other) : _meshes(other._meshes)
{
}

Model::~Model(void)
{

}

void	Model::LoadModelFromFile(const char* filename)
{

}
