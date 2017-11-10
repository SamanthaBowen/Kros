#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_SyncLayer_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_SyncLayer_hpp

#include <memory>
#include <vector>

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#endif

#include "SyncObject.hpp"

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

	class SyncLayer
	{
		friend class detail::Context;

		public:
			void Flush();
			void Finish();

			constexpr SyncObject GetSync(GLsync name);
			// TODO: bool IsValidSync(GLsync name);
			SyncObject CreateFenceSync(GLenum condition, GLbitfield flags);
			void DeleteSync(SyncObject sync);
		private:
			SyncLayer() = default;
	};

	constexpr SyncObject SyncLayer::GetSync(GLsync name)
	{
		return SyncObject(name);
	}
}
}
}
}
}

#endif
