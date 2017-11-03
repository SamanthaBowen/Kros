#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_QueryLayer_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_QueryLayer_hpp

#include <memory>

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#endif

#include <Unicorn/Utils/array_view.hpp>

#include "QueryRef.hpp"
#include "QueryTargetRef.hpp"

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

	class QueryLayer
	{
		friend class detail::Context;

		public:
			constexpr QueryRef GetQuery(GLuint id)
			{
				// TODO: Check if valid?
				return QueryRef(id);
			}

			constexpr QueryTargetRef GetQueryTarget(GLenum name)
			{
				// TODO: Check if valid?
				return QueryTargetRef(name);
			}

			void Create(GLsizei n, GLuint (&out)[]);
			void Delete(Utils::array_view<GLuint> queries);
			// TODO: bool IsQuery(GLsizei id);
		private:
			QueryLayer() = default;
	};
}
}
}
}
}

#endif
