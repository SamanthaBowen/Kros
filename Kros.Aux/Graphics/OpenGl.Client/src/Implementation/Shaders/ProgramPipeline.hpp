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

#ifndef Kros_Aux_Graphics_OpenGl_Implementation_ProgramPipeline_hpp
#define Kros_Aux_Graphics_OpenGl_Implementation_ProgramPipeline_hpp

#include <string>

#include "Program.hpp"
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

	class ProgramPipeline :
		public IdentifiedObject
	{
		friend class OpenGl::ShaderLayer;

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

#endif
