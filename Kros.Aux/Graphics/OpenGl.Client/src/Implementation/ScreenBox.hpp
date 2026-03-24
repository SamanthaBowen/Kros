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

#ifndef Kros_Aux_Graphics_OpenGl_Implementation_ScreenBox_hpp
#define Kros_Aux_Graphics_OpenGl_Implementation_ScreenBox_hpp

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#include <GL/gl.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#include <GL/gl.h>
#endif

namespace Kros
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	struct ScreenBox
	{
		GLint X;
		GLint Y;
		GLsizei Width;
		GLsizei Height;

		constexpr ScreenBox(GLint x, GLint y, GLsizei width, GLsizei height) :
			X(x), Y(y), Width(width), Height(height)
		{
		}

		constexpr GLdouble GetAspectRatio() const
		{
			return GLdouble(Width) / GLdouble(Height);
		}
	};
}
}
}
}

#endif
