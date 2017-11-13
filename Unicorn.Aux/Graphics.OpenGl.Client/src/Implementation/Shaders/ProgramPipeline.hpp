#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_ProgramPipeline_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_ProgramPipeline_hpp

#include <string>

#include "Program.hpp"
#include "../IdentifiedObject.hpp"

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

	class ProgramPipeline :
		public IdentifiedObject
	{
		friend class ShaderLayer;

		public:
			void GetParameter(GLenum pname, GLint &param);
			void GetParameter(GLenum pname, GLint (&param)[]);

			// TODO: ActiveShaderProgram?

			std::basic_string<GLchar> GetInfoLog();
			void UseStages(GLbitfield stages, Program program);
			void Validate();
		private:
			constexpr ProgramPipeline(GLuint id) :
				IdentifiedObject(GL_PROGRAM_PIPELINE, id)
			{
			}
	};
}
}
}
}
}

#endif
