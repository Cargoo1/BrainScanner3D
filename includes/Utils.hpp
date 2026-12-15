/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Utils.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 15:00:41 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/15 17:09:26 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#define GLFW_INCLUDE_NONE

#define GL_GLEXT_PROTOTYPES

#define WIN_WIDTH 800

#define WIN_HEIGHT 600

#define IS_ZERO(x) \
	x < 1e-9

#include <GLFW/glfw3.h>

#include <fstream>

#include <sstream>

#include <GL/gl.h>

#include <exception>

#include <vector>

#include <string>

#include <iostream>

#include <unistd.h>

#include <glm/glm.hpp>

#include <glm/ext/matrix_transform.hpp>

#define GLM_ENABLE_EXPERIMENTAL

#include <glm/gtx/string_cast.hpp>

#include <glm/gtc/type_ptr.hpp>

#include <glm/gtx/quaternion.hpp>

#include <RenderError.hpp>
