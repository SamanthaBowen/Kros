#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_VertexArrayLayer_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_VertexArrayLayer_hpp

#include <memory>

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#endif

#include <Unicorn/Utils/array_view.hpp>

#include "VertexArray.hpp"
#include "VertexArrayTarget.hpp"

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
	class VertexArray;

	class VertexArrayLayer
	{
		friend class detail::Context;

		public:
			constexpr VertexArray GetVertexArray(GLuint id)
			{
				// TODO: Check if valid?
				return VertexArray(id);
			}

			constexpr VertexArrayTarget GetVertexArrayTarget()
			{
				return VertexArrayTarget();
			}

			void Create(GLsizei n, GLuint (&out)[]);
			void Delete(Utils::array_view<GLuint> vertexArrays);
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
