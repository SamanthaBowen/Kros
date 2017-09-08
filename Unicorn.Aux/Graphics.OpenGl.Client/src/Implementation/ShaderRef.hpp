#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_ShaderRef_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_ShaderRef_hpp

#include <string>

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

	class ShaderRef
	{
		friend class ShaderLayer;

		public:
			void GetParameter(GLenum pname, GLint &param);
			void GetParameter(GLenum pname, GLint (&param)[]);

			GLenum GetShaderType();

			GLsizei GetSourceLength();
			std::basic_string<GLchar> GetSource();
			void GetSource(GLsizei bufSize, GLsizei *length, GLchar *source);
			void SetSource(GLsizei count, const GLchar *const *string, const GLint *length);

			void Compile();
		private:
			GLuint mId;

			constexpr ShaderRef(GLuint id) :
				mId(id)
			{
			}
	};
}
}
}
}
}

#endif
