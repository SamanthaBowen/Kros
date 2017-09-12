#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_ShaderRef_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_ShaderRef_hpp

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
			const GLuint Id;

			void GetParameter(GLenum pname, GLint &param);
			void GetParameter(GLenum pname, GLint (&param)[]);

			GLenum GetShaderType();

			GLsizei GetSourceLength();
			std::basic_string<GLchar> GetSource();
			void GetSource(GLsizei bufSize, GLsizei *length, GLchar *source);
			void SetSource(std::vector<std::basic_string<GLchar>> sources);

			void Compile();
		private:
			constexpr ShaderRef(GLuint id) :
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
