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

#ifndef Kros_Aux_Graphics_OpenGl_detail_gl_core
#define Kros_Aux_Graphics_OpenGl_detail_gl_core

#define GL_GLEXT_PROTOTYPES

#include <type_traits>
#include <GL/glcorearb.h>

#include "Originals/Macros.hpp"

#include "gl_core/BufferObject.hpp"
#include "gl_core/Context.hpp"
#include "gl_core/Draw.hpp"
#include "gl_core/Enable.hpp"
#include "gl_core/Framebuffer.hpp"
#include "gl_core/Get.hpp"
#include "gl_core/Label.hpp"
#include "gl_core/PostFragment.hpp"
#include "gl_core/Program.hpp"
#include "gl_core/ProgramPipeline.hpp"
#include "gl_core/Query.hpp"
#include "gl_core/Rasterization.hpp"
#include "gl_core/Shader.hpp"
#include "gl_core/Synchronization.hpp"
#include "gl_core/Texture.hpp"
#include "gl_core/TransformFeedback.hpp"
#include "gl_core/VertexArrayObject.hpp"
#include "gl_core/Viewport.hpp"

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
		// Vertex Specification
		DECLARE_ORIGINAL_GL(PrimitiveRestartIndex);
		DECLARE_ORIGINAL_GL(ProvokingVertex);
	}
}
}
}
}
}
}

#endif
