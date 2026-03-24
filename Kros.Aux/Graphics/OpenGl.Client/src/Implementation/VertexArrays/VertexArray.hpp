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

#ifndef Kros_Aux_Graphics_OpenGl_Implementation_VertexArray_hpp
#define Kros_Aux_Graphics_OpenGl_Implementation_VertexArray_hpp

#include <string>
#include <vector>

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#endif

#include <glm/glm.hpp>

#include "../IdentifiedObject.hpp"

namespace Kros
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	class VertexArrayLayer;

	/*
		Vao : class
			_.Attributes : list(AttributeArray)

		AttributeArray : class
			_.IsEnabled : mutable(bool)
			_.Start : union({ClientPointer : address}, {Buffer : BufferObject, Pointer : address})
			_.Stride : offset
			# ...
	*/

	class VertexArray :
		public IdentifiedObject
	{
		friend class OpenGl::VertexArrayLayer;

		private:
			constexpr VertexArray(GLuint id) :
				IdentifiedObject(GL_VERTEX_ARRAY, id)
			{
			}
	};
}
}
}
}

#endif
