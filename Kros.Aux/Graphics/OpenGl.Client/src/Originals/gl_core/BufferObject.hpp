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

#ifndef Kros_Aux_Graphics_OpenGl_detail_gl_core_BufferObject_hpp
#define Kros_Aux_Graphics_OpenGl_detail_gl_core_BufferObject_hpp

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
		// Buffer Objects
		DECLARE_ORIGINAL_GL(BindBuffer);
		DECLARE_ORIGINAL_GL(BindBufferBase);
		DECLARE_ORIGINAL_GL(BindBufferRange);
		DECLARE_ORIGINAL_GL(BufferData);
		DECLARE_ORIGINAL_GL(BufferStorage);
		DECLARE_ORIGINAL_GL(BufferSubData);
		DECLARE_ORIGINAL_GL(CopyBufferSubData);
		DECLARE_ORIGINAL_GL(DeleteBuffers);
		DECLARE_ORIGINAL_GL(FlushMappedBufferRange);
		DECLARE_ORIGINAL_GL(GenBuffers);
		DECLARE_ORIGINAL_GL(GetBufferPointerv);
		DECLARE_ORIGINAL_GL(MapBuffer);
		DECLARE_ORIGINAL_GL(MapBufferRange);
		DECLARE_ORIGINAL_GL(UnmapBuffer);
	}
}
}
}
}
}
}

#endif
