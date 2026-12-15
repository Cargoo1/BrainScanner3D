/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RenderError.hpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 17:08:17 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/15 17:08:39 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <exception>
#include <string>

class	RenderError : public std::exception
{
	public:
		RenderError(const std::string& error_log);
		virtual const char * what() const throw();
	private:
		std::string _error_log;
};
