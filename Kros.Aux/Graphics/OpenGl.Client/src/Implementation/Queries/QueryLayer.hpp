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

#ifndef Kros_Aux_Graphics_OpenGl_Implementation_QueryLayer_hpp
#define Kros_Aux_Graphics_OpenGl_Implementation_QueryLayer_hpp

#include <memory>

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#endif

#include <Kros/Utils/array_view.hpp>

#include "Query.hpp"
#include <Implementation/Queries/QueryTarget.hpp>

namespace Kros
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	class Context;

	class QueryLayer
	{
		friend class OpenGl::Context;

		public:
			constexpr Query GetQuery(GLuint id)
			{
				// TODO: Check if valid?
				return Query(id);
			}

			constexpr QueryTarget GetQueryTarget(GLenum name)
			{
				// TODO: Check if valid?
				return QueryTarget(name);
			}

			void Create(GLsizei n, GLuint (&out)[]);
			void Delete(Utils::array_view<GLuint> queries);
			// TODO: bool IsQuery(GLsizei id);
		private:
			QueryLayer() = default;
	};
}
}
}
}

#endif
