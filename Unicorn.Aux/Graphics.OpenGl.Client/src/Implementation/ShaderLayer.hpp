#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_ShaderLayer_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_ShaderLayer_hpp

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#include <GL/gl.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#include <GL/gl.h>
#endif

#include <glm/glm.hpp>

#include "ProgramRef.hpp"
#include "ShaderRef.hpp"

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

	class ShaderLayer
	{
		friend class Context;

		public:
			constexpr ShaderRef GetShader(GLuint shader)
			{
				// TODO: Check if valid shader?
				return ShaderRef(shader);
			}

			constexpr ProgramRef GetProgram(GLuint program)
			{
				return ProgramRef(program);
			}

			ShaderRef CreateShader(GLenum shaderType);
			void DeleteShader(ShaderRef shader);

			ProgramRef CreateProgram();
			void DeleteProgram(ProgramRef program);
			ProgramRef GetCurrentProgram();
			void UseProgram(ProgramRef program);

			GLuint GetMaxUniformLocations() const;
			GLuint GetMaxSubroutineUniformLocations() const;
		private:
			Context *const mContext;
			GLuint mCurrentProgramId;
			const GLuint ReservedUniformLocationsCount;

			ShaderLayer(Context *context);

			void UpdateReservedUniforms();
			GLuint GetReservedUniformLocation(GLuint internalId);
	};
}
}
}
}
}

#endif
