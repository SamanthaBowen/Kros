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

#ifndef Kros_Aux_Graphics_OpenGl_Implementation_Sampler_hpp
#define Kros_Aux_Graphics_OpenGl_Implementation_Sampler_hpp

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#endif

#include "../IdentifiedObject.hpp"

namespace Kros
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	class TextureLayer;

	class Sampler :
		public IdentifiedObject
	{
		friend class OpenGl::TextureLayer;

		public:
			void SetParameter(GLenum pname, GLfloat value);
			void SetParameter(GLenum pname, GLint value);
			// TODO: void SetParameter(GLenum pname, GLfloat (&value)[]);
			// TODO: void SetParameter(GLenum pname, GLint (&value)[]);
			// TODO: void SetParameterInternal(GLenum pname, GLint (&value)[]);
			// TODO: void SetParameterInternal(GLenum pname, GLuint (&value)[]);
		private:
			constexpr Sampler(GLuint id) :
				IdentifiedObject(GL_SAMPLER, id)
			{
			}
	};
}
}
}
}

#endif
