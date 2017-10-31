#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_ProgramPipelineRef_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_ProgramPipelineRef_hpp

#include <string>

#include "ProgramRef.hpp"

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
	class ShaderLayer;

	class ProgramPipelineRef
	{
		friend class ShaderLayer;

		public:
			const GLuint Id;

			void GetParameter(GLenum pname, GLint &param);
			void GetParameter(GLenum pname, GLint (&param)[]);

			// TODO: ActiveShaderProgram?

			std::basic_string<GLchar> GetInfoLog();
			void UseStages(GLbitfield stages, ProgramRef program);
			void Validate();
		private:
			constexpr ProgramPipelineRef(GLuint id) :
				Id(id)
			{
			}
	};
}
}
}
}
}

#endif
