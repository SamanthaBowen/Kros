#ifndef Unicorn_Aux_Graphics_OpenGl_detail_gl_arb_178_hpp
#define Unicorn_Aux_Graphics_OpenGl_detail_gl_arb_178_hpp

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
	namespace gl_arb_178
	{
		// GetUniform
		DECLARE_ORIGINAL_GL_ARB(GetUniformi64v);
		DECLARE_ORIGINAL_GL_ARB(GetUniformui64v);
		DECLARE_ORIGINAL_GL_ARB(GetnUniformi64v);
		DECLARE_ORIGINAL_GL_ARB(GetnUniformui64v);

		// ProgramUniform
		DECLARE_ORIGINAL_GL_ARB(ProgramUniform1i64);
		DECLARE_ORIGINAL_GL_ARB(ProgramUniform1i64v);
		DECLARE_ORIGINAL_GL_ARB(ProgramUniform1ui64);
		DECLARE_ORIGINAL_GL_ARB(ProgramUniform1ui64v);
		DECLARE_ORIGINAL_GL_ARB(ProgramUniform2i64v);
		DECLARE_ORIGINAL_GL_ARB(ProgramUniform2ui64v);
		DECLARE_ORIGINAL_GL_ARB(ProgramUniform3i64v);
		DECLARE_ORIGINAL_GL_ARB(ProgramUniform3ui64v);
		DECLARE_ORIGINAL_GL_ARB(ProgramUniform4i64v);
		DECLARE_ORIGINAL_GL_ARB(ProgramUniform4ui64v);
	}
}
}
}
}
}
}

#endif
