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

#ifndef Kros_Aux_Graphics_OpenGl_detail_gl_core_TransformFeedback_hpp
#define Kros_Aux_Graphics_OpenGl_detail_gl_core_TransformFeedback_hpp

#define GL_GLEXT_PROTOTYPES

#include <type_traits>
#include <GL/glcorearb.h>

#include "Originals/Macros.hpp"

namespace Kros
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
namespace detail
{
namespace Originals
{
	namespace gl_core
	{
		// Transform Feedbacks
		DECLARE_ORIGINAL_GL(BeginTransformFeedback);
		DECLARE_ORIGINAL_GL(BindTransformFeedback);
		DECLARE_ORIGINAL_GL(DeleteTransformFeedbacks);
		DECLARE_ORIGINAL_GL(EndTransformFeedback);
		DECLARE_ORIGINAL_GL(GenTransformFeedbacks);
		DECLARE_ORIGINAL_GL(IsTransformFeedback);
		DECLARE_ORIGINAL_GL(PauseTransformFeedback);
		DECLARE_ORIGINAL_GL(ResumeTransformFeedback);
	}
}
}
}
}
}
}

#endif
