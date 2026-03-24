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

#ifndef Kros_Aux_Graphics_OpenGl_Implementation_QueryTarget_hpp
#define Kros_Aux_Graphics_OpenGl_Implementation_QueryTarget_hpp

#include <string>
#include <vector>

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#endif

#include "Query.hpp"

namespace Kros
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	class QueryLayer;

	class QueryTarget
	{
		friend class OpenGl::QueryLayer;

		public:
			GLenum Name;

			// TODO: void Begin(QueryRef query);
			// TODO: void Begin(GLuint index, QueryRef query);
			// TODO: void End();
			// TODO: void End(GLuint index);
			// TODO: void GetParameter(GLenum pname, GLint (&params)[]);
			// TODO: void GetParameter(GLuint index, GLenum pname, GLint (&params)[]);
			// TODO: void Counter(QueryRef query);
		private:
			constexpr QueryTarget(GLenum name) :
				Name(name)
			{
			}
	};
}
}
}
}

#endif
