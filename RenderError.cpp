/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RenderError.cpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 17:08:48 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/15 17:09:15 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <RenderError.hpp>

RenderError::RenderError(const std::string& error_log)
{
	this->_error_log = error_log;
}

const char*	RenderError::what() const throw()
{
	return this->_error_log.c_str();
}

