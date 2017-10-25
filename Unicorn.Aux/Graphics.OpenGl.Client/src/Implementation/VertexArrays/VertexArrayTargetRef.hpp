#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_VertexArrayTargetRef_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_VertexArrayTargetRef_hpp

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

#include "VertexArrayRef.hpp"

namespace Unicorn
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
namespace detail
{
	class VertexArrayLayer;

	class VertexArrayTargetRef
	{
		friend class detail::VertexArrayLayer;

		public:
			void Bind(VertexArrayRef vertexArray);

			void EnableAttributeArray(GLuint attributeArray);
			void DisableAttributeArray(GLuint attributeArray);

			// TODO: SetAttributeFormat(GLuint attribIndex, GLint size, GLenum type, [GLboolean normalized], GLuint relativeOffset);
			// TODO: SetAttributeBinding(GLuint attributeIndex, GLuint bindingIndex)
			// TODO: BindVertexBuffer(GLuint bindingIndex, BufferObjectRef buffer, GLintptr offset, GLsizei stride);

			// TODO: SetAttributePointer as defined by https://www.khronos.org/opengl/wiki/Vertex_Specification

			/* TODO: .
				SetAttributeBindingDivisor
				SetAttributeDivisor as defined by https://www.khronos.org/opengl/wiki/Vertex_Specification

				GetAttributePointer
			*/
		private:
			constexpr VertexArrayTargetRef()
			{
			}
	};
}
}
}
}
}

#endif
