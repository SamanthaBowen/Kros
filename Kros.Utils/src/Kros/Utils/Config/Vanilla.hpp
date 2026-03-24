/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_Utils_Config_config_hpp
#define Kros_Utils_Config_config_hpp

#include <utility>

// Setup Up Config Info
#ifdef _LIBCPP_VERSION
#define KROS_USING_LIBCPP true
#else
#define KROS_USING_LIBCPP false
#endif

#if __cplusplus >= 201703L
#define KROS_USING_CPP_LEAST2017
#endif

// Boost
#if KROS_USING_LIBCPP
#define BOOST_NO_AUTO_PTR
#endif

#endif
