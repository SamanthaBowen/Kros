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

#ifndef Kros_Aux_Graphics_OpenGl_Implementation_VertexArrayTarget_hpp
#define Kros_Aux_Graphics_OpenGl_Implementation_VertexArrayTarget_hpp

#include <string>
#include <vector>

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#include <GL/gl.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#include <GL/gl.h>
#endif

#include "VertexArray.hpp"
#include "../BufferObjects/BufferObject.hpp"

namespace Kros
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	class VertexArrayLayer;

	class VertexArrayTarget
	{
		friend class OpenGl::VertexArrayLayer;

		public:
			void Bind(VertexArray vertexArray);

			void EnableAttributeArray(GLuint attributeArray);
			void DisableAttributeArray(GLuint attributeArray);

			void SetAttributeFormatF(GLuint attribIndex, GLint size, GLenum type, bool normalized, GLuint relativeOffset);
			void SetAttributeFormatI(GLuint attribIndex, GLint size, GLenum type, GLuint relativeOffset);
			void SetAttributeFormatL(GLuint attribIndex, GLint size, GLenum type, GLuint relativeOffset);
			void SetAttributeBinding(GLuint attributeIndex, GLuint bindingIndex);
			void BindVertexBuffer(GLuint bindingIndex, BufferObject buffer, GLintptr offset, GLsizei stride);

			// TODO: Implement these Client-Side as defined by https://www.khronos.org/opengl/wiki/Vertex_Specification
			void SetAttributePointerF(GLuint index, GLint size, GLenum type, bool normalized, GLsizei stride, ptrdiff_t offset);
			void SetAttributePointerI(GLuint index, GLint size, GLenum type, GLsizei stride, ptrdiff_t offset);
			void SetAttributePointerL(GLuint index, GLint size, GLenum type, GLsizei stride, ptrdiff_t offset);

			/* TODO: .
				SetAttributeBindingDivisor
				SetAttributeDivisor as defined by https://www.khronos.org/opengl/wiki/Vertex_Specification

				GetAttributePointer
			*/

			// TODO: Built-In Compatability Attributes like Vertex, Color, Normal, etc.
		private:
			constexpr VertexArrayTarget()
			{
			}
	};
}
}
}
}

#endif
