/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Model.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 13:55:13 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/17 15:16:15 by acamargo         ###   ########.fr       */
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

	void Draw(const Shader& shader);

private:
	void	LoadModelFromFile_(const char* filename);
	std::vector<Mesh> _meshes;
};
