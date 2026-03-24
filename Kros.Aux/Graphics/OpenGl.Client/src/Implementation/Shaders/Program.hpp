/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_Aux_Graphics_OpenGl_Implementation_Program_hpp
#define Kros_Aux_Graphics_OpenGl_Implementation_Program_hpp

#include <string>
#include <glm/glm.hpp>
#include <Kros/Utils/array_view.hpp>

#include "Shader.hpp"
#include "../IdentifiedObject.hpp"

namespace Kros
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	class ShaderLayer;

	class Program :
		public IdentifiedObject
	{
		friend class OpenGl::ShaderLayer;

		template <typename T, size_t L>
		using array = T[L];

		public:
			template <typename T>
			void GetParameter(GLenum pname, GLint &param);

			void GetParameter(GLenum pname, GLint &param);
			void GetParameter(GLenum pname, GLint (&param)[]);

			void SetParameter(GLenum pname, GLint value);

			void GetAttachedShaders(GLsizei maxCount, GLsizei *count, GLuint *shaders);

			void AttachShader(Shader shader);
			void DetachShader(Shader shader);

			void Link();
			void Validate();

			void GetInfoLog(GLsizei maxLength, GLsizei *length, GLchar *infoLog);

			GLint GetAttributeLocation(const GLchar *name);
			void BindAttributeLocation(GLuint index, const GLchar *name);

			GLint GetUniformLocation(const GLchar *name);
			void GetActiveUniform(GLuint index, GLsizei bufSize, GLsizei *length, GLint *size, GLenum *type, GLchar *name);

			// TODO: GetFragmentDataLocation
			void SetFragmentDataLocation(GLuint colorNumber, const char *name);
			void SetFragmentDataLocation(GLuint colorNumber, GLuint index, const char *name);

			// TODO: GetTransformFeedbackVaryings
			void SetTransformFeedbackVaryings(Utils::array_view<const GLchar *> varyings, GLenum bufferMode);

			void GetUniform(GLint location, GLfloat *values);
			void GetUniform(GLint location, GLint *values);
			void GetUniform(GLint location, GLuint *values);
			void GetUniform(GLint location, GLdouble *values);

			void GetUniform(GLint location, GLsizei bufSize, GLfloat *values);
			void GetUniform(GLint location, GLsizei bufSize, GLint *values);
			void GetUniform(GLint location, GLsizei bufSize, GLuint *values);
			void GetUniform(GLint location, GLsizei bufSize, GLdouble *values);

			void SetUniform(GLint location, GLfloat value);
			void SetUniform(GLint location, GLint value);
			void SetUniform(GLint location, GLuint value);

			void SetUniform(GLint location, const glm::mat2 &value, bool transposed = false);
			void SetUniform(GLint location, const glm::mat3 &value, bool transposed = false);
			void SetUniform(GLint location, const glm::mat4 &value, bool transposed = false);

			void SetUniform(GLint location, const GLfloat *values, size_t count);
			void SetUniform(GLint location, const GLint *values, size_t count);
			void SetUniform(GLint location, const GLuint *values, size_t count);
			void SetUniform(GLint location, const array<GLfloat, 2> *values, size_t count);
			void SetUniform(GLint location, const array<GLint, 2> *values, size_t count);
			void SetUniform(GLint location, const array<GLuint, 2> *values, size_t count);
			void SetUniform(GLint location, const array<GLfloat, 3> *values, size_t count);
			void SetUniform(GLint location, const array<GLint, 3> *values, size_t count);
			void SetUniform(GLint location, const array<GLuint, 3> *values, size_t count);
			void SetUniform(GLint location, const array<GLfloat, 4> *values, size_t count);
			void SetUniform(GLint location, const array<GLint, 4> *values, size_t count);
			void SetUniform(GLint location, const array<GLuint, 4> *values, size_t count);
			// TODO: void SetUniform(GLint, const array<GLint64/GLuint64, 2/3/4> *, size_t);

			void SetUniform(GLint location, const glm::mat2 *values, size_t count, bool transposed = false);
			void SetUniform(GLint location, const glm::mat3 *values, size_t count, bool transposed = false);
			void SetUniform(GLint location, const glm::mat4 *values, size_t count, bool transposed = false);

			// ARB Extension 178
			void GetUniform(GLint location, GLint64 *values);
			void GetUniform(GLint location, GLuint64 *values);
			void GetUniform(GLint location, GLsizei bufSize, GLint64 *values);
			void GetUniform(GLint location, GLsizei bufSize, GLuint64 *values);
			void SetUniform(GLint location, GLint64 value);
			void SetUniform(GLint location, GLuint64 value);
			void SetUniform(GLint location, const GLint64 *values, size_t count);
			void SetUniform(GLint location, const GLuint64 *values, size_t count);
			void SetUniform(GLint location, const array<GLint64, 2> *values, size_t count);
			void SetUniform(GLint location, const array<GLuint64, 2> *values, size_t count);
			void SetUniform(GLint location, const array<GLint64, 3> *values, size_t count);
			void SetUniform(GLint location, const array<GLuint64, 3> *values, size_t count);
			void SetUniform(GLint location, const array<GLint64, 4> *values, size_t count);
			void SetUniform(GLint location, const array<GLuint64, 4> *values, size_t count);


			template <typename T, size_t L>
			void SetUniform(GLint location, const array<T, L> &value)
			{
				SetUniform(location, &value, 1);
			}

			/*
				TODO:
					BindFragDataLocation{Indexed}
					GetAttachedShaders
					GetBinary
					SetBinary
					SetParameter
			*/
		private:
			constexpr Program(GLuint id) :
				IdentifiedObject(GL_PROGRAM, id)
			{
			}
	};
}
}
}
}

#endif
