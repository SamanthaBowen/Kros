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

#ifndef Kros_Aux_Graphics_OpenGl_detail_gl_core_PostFragment_hpp
#define Kros_Aux_Graphics_OpenGl_detail_gl_core_PostFragment_hpp

#define GL_GLEXT_PROTOTYPES

#include <type_traits>
#include <GL/glcorearb.h>

#include "Originals/Macros.hpp"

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
	namespace gl_core
	{
		// Post Fragment
		DECLARE_ORIGINAL_GL(BlendColor);
		DECLARE_ORIGINAL_GL(BlendEquationSeparate);
		DECLARE_ORIGINAL_GL(BlendEquationSeparatei);
		DECLARE_ORIGINAL_GL(BlendFunc);
		DECLARE_ORIGINAL_GL(BlendFunci);
		DECLARE_ORIGINAL_GL(BlendFuncSeparate);
		DECLARE_ORIGINAL_GL(BlendFuncSeparatei);
		DECLARE_ORIGINAL_GL(DepthFunc);
		DECLARE_ORIGINAL_GL(LogicOp);
		DECLARE_ORIGINAL_GL(StencilFunc);
		DECLARE_ORIGINAL_GL(StencilFuncSeparate);
		DECLARE_ORIGINAL_GL(StencilOp);
		DECLARE_ORIGINAL_GL(StencilOpSeparate);
	}
}
}
}
}
}
}

#endif
