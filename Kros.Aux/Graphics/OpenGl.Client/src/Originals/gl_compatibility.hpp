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

#ifndef Kros_Aux_Graphics_OpenGl_detail_gl_compatibility
#define Kros_Aux_Graphics_OpenGl_detail_gl_compatibility

#define GL_GLEXT_PROTOTYPES

#include <type_traits>
#include <GL/gl.h>

#define DECLARE_ORIGINAL_GL(name) extern decltype(gl ## name) *const name

namespace Kros
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
namespace detail
{
namespace Originals
{
	namespace gl_compatibility
	{
		// Matrix
		DECLARE_ORIGINAL_GL(MatrixMode);
		DECLARE_ORIGINAL_GL(LoadMatrixd);
	}
}
}
}
}
}
}

#endif
