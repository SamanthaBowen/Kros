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

			// TODO: SetAttributePointer

			/* TODO: .
				BindVertexBuffer
				GetAttributePointer
				SetAttributeBinding
				SetAttributeDivisor
				SetAttributeFormat
				SetAttributeBindingDivisor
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
