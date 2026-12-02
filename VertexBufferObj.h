/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   VertexBufferObj.h                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 17:01:31 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/02 17:36:36 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include "Utils.h"

class	VertexBufferObj
{
public:
	VertexBufferObj();
	VertexBufferObj(VertexBufferObj const& other);
	~VertexBufferObj();

	bool	setId(GLuint id);
	std::vector<GLfloat>&	getObjData(void);
	GLuint&					getId(void);
private:
	GLuint					_id;
	std::vector<GLfloat>	_obj_data;
};
