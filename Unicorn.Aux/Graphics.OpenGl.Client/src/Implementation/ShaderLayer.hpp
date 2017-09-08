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

		template <typename T, size_t L>
		using array = T[L];

		public:
			constexpr ShaderRef GetShader(GLuint shader)
			{
				// TODO: Check if valid shader?
				return ShaderRef(shader);
			}

			GLuint GetMaxUniformLocations() const;
			GLuint GetMaxSubroutineUniformLocations() const;

			void SetProgramUniform(GLuint program, GLint location, GLfloat value);
			void SetProgramUniform(GLuint program, GLint location, GLint value);
			void SetProgramUniform(GLuint program, GLint location, GLuint value);
			void SetProgramUniform(GLuint program, GLint location, const GLfloat *values, size_t count);
			void SetProgramUniform(GLuint program, GLint location, const GLint *values, size_t count);
			void SetProgramUniform(GLuint program, GLint location, const GLuint *values, size_t count);
			void SetProgramUniform(GLuint program, GLint location, const array<GLfloat, 2> *values, size_t count);
			void SetProgramUniform(GLuint program, GLint location, const array<GLint, 2> *values, size_t count);
			void SetProgramUniform(GLuint program, GLint location, const array<GLuint, 2> *values, size_t count);
			void SetProgramUniform(GLuint program, GLint location, const array<GLfloat, 3> *values, size_t count);
			void SetProgramUniform(GLuint program, GLint location, const array<GLint, 3> *values, size_t count);
			void SetProgramUniform(GLuint program, GLint location, const array<GLuint, 3> *values, size_t count);
			void SetProgramUniform(GLuint program, GLint location, const array<GLfloat, 4> *values, size_t count);
			void SetProgramUniform(GLuint program, GLint location, const array<GLint, 4> *values, size_t count);
			void SetProgramUniform(GLuint program, GLint location, const array<GLuint, 4> *values, size_t count);

			template <typename T, size_t L>
			void SetProgramUniform(GLuint program, GLint location, const array<T, L> &value)
			{
				SetProgramUniform(program, location, &value, 1);
			}
		private:
			const GLuint ReservedUniformLocationsCount;

			ShaderLayer();

			GLuint GetReservedUniformLocation(GLuint internalId);
	};
}
}
}
}
}

#endif
