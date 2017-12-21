#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_ShaderStage_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_ShaderStage_hpp

#include <string>
#include <vector>

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#endif

namespace Unicorn
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	class ShaderLayer;

	class ShaderStage
	{
		friend class OpenGl::ShaderLayer;

		public:
			// Common
			GLint GetMaxUniformComponents();

			// Common and Combined
			GLint GetMaxAtomicCounters();
			GLint GetMaxAtomicCounterBuffers();
			GLint GetMaxTextureImageUnits();
			GLint GetMaxImageUniforms();
		protected:
			GLenum mMaxUniformComponentsName;
			GLenum mMaxAtomicCountersName;
			GLenum mMaxAtomicCounterBuffersName;
			GLenum mMaxTextureImageUnitsName;
			GLenum mMaxImageUniformsName;

			ShaderStage
			(
				GLenum maxUniformComponentsName,
				GLenum maxAtomicCountersName,
				GLenum maxAtomicCounterBuffersName,
				GLenum maxTextureImageUnitsName,
				GLenum maxImageUniformsName
			);
	};
}
}
}
}

#endif
