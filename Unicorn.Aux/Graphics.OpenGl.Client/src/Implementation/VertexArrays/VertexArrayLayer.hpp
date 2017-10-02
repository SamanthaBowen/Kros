#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_VertexArrayLayer_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_VertexArrayLayer_hpp

#include <memory>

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
#include "VertexArrayTargetRef.hpp"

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
	class Context;
	class VertexArrayRef;

	class VertexArrayLayer
	{
		friend class detail::Context;

		public:
			constexpr VertexArrayRef GetVertexArray(GLuint id)
			{
				// TODO: Check if valid?
				return VertexArrayRef(id);
			}

			constexpr VertexArrayTargetRef GetVertexArrayTarget()
			{
				return VertexArrayTargetRef();
			}

			void Create(GLsizei n, GLuint (&out)[]);
			void Delete(const GLuint (&vertexArrays)[], GLsizei vertexArraysSize);
			// TODO: bool IsValidVertexArray(GLsizei id);
		private:
			VertexArrayLayer() = default;
	};
}
}
}
}
}

#endif
