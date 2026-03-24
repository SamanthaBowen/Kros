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

#include "Libraries.hpp"

// Remember that these can be set to RTLD_NEXT.

void *const Kros::Aux::Graphics::OpenGl::detail::Originals::GlLibrary = dlopen("/usr/lib/libGL.so", RTLD_LAZY);
void *const Kros::Aux::Graphics::OpenGl::detail::Originals::GlxLibrary = dlopen("/usr/lib/libGLX.so", RTLD_LAZY);
