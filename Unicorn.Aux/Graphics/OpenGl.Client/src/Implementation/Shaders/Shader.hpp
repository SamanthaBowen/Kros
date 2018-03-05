#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_Shader_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_Shader_hpp

#include <string>
#include <vector>

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#endif

#include <glm/glm.hpp>

#include "../IdentifiedObject.hpp"

namespace Unicorn
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	class ShaderLayer;

	class Shader :
		public IdentifiedObject
	{
		friend class OpenGl::ShaderLayer;

		public:
			void GetParameter(GLenum pname, GLint &param);
			void GetParameter(GLenum pname, GLint (&param)[]);

			GLenum GetShaderType();

			std::basic_string<GLchar> GetInfoLog();

			GLsizei GetSourceLength();
			std::basic_string<GLchar> GetSource();
			void SetSource(std::vector<std::basic_string<GLchar>> sources);

			void Compile();

			// TODO: Interweaved Array View?
			void Specialize
			(
				std::basic_string<GLchar> entryPoint,
				GLuint constantsCount,
				const GLuint (&constantIndexes)[],
				const GLuint (&constantValues)[]
			);
		private:
			ShaderLayer *const mLayer;

			constexpr Shader(ShaderLayer *layer, GLuint id) :
				IdentifiedObject(GL_SHADER, id),
				mLayer(layer)
			{
			}
	};
}
}
}
}

#endif
