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

#ifndef Kros_Aux_Graphics_OpenGl_Implementation_TransformFeedbackTargetRef_hpp
#define Kros_Aux_Graphics_OpenGl_Implementation_TransformFeedbackTargetRef_hpp

#include <string>
#include <vector>

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#endif

#include "TransformFeedback.hpp"

namespace Kros
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	class TransformFeedbackLayer;

	class TransformFeedbackTarget
	{
		friend class OpenGl::TransformFeedbackLayer;

		public:
			GLenum Name;

			// TODO: GetCurrent
			void SetCurrent(TransformFeedback vertexArray);
		private:
			constexpr TransformFeedbackTarget(GLenum name) :
				Name(name)
			{
			}
	};
}
}
}
}

#endif
