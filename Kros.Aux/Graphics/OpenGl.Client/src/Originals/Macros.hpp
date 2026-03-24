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

#ifndef Kros_Aux_Graphics_OpenGl_Originals_Macros_hpp
#define Kros_Aux_Graphics_OpenGl_Originals_Macros_hpp

#define DECLARE_ORIGINAL_GL(name) extern decltype(gl ## name) *const name
#define DECLARE_ORIGINAL_GL_ARB(name) extern decltype(gl ## name ## ARB) *const name

#endif
