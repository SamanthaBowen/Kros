#ifndef Unicorn_Aux_Graphics_OpenGl_detail_gl_core_ProgramPipelines_hpp
#define Unicorn_Aux_Graphics_OpenGl_detail_gl_core_ProgramPipelines_hpp

#define GL_GLEXT_PROTOTYPES

#include <type_traits>
#include <GL/glcorearb.h>

#include "Originals/Macros.hpp"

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
namespace Originals
{
	namespace gl_core
	{
		// Program Pipelines
		DECLARE_ORIGINAL_GL(BindProgramPipeline);
		DECLARE_ORIGINAL_GL(DeleteProgramPipelines);
		DECLARE_ORIGINAL_GL(GenProgramPipelines);
		DECLARE_ORIGINAL_GL(GetProgramPipelineiv);
		DECLARE_ORIGINAL_GL(GetProgramPipelineInfoLog);
		DECLARE_ORIGINAL_GL(UseProgramStages);
		DECLARE_ORIGINAL_GL(ValidateProgramPipeline);
	}
}
}
}
}
}
}

#endif
