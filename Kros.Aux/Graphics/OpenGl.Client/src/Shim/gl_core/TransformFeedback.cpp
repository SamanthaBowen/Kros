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

#include <Kros/Utils/Plusplus.hpp>

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"
#include <GL/glcorearb.h>

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Utils::Plusplus;

using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

static inline TransformFeedbackLayer *GetTransformFeedbackLayer()
{
	return Context::GetCurrent()->GetTransformFeedbackLayer();
}

extern "C"
{
	void glBeginTransformFeedback(GLenum primitiveMode)
	{
		GetTransformFeedbackLayer()->Begin(primitiveMode);
	}

	void glBindTransformFeedback(GLenum target, GLuint id)
	{
		auto transformFeedback = GetTransformFeedbackLayer()->GetTransformFeedback(id);

		GetTransformFeedbackLayer()->GetTransformFeedbackTarget(target).SetCurrent(transformFeedback);
	}

	void glDeleteTransformFeedbacks(GLsizei n, const GLuint *ids)
	{
		GetTransformFeedbackLayer()->Delete(array_view(ids, n));
	}

	void glEndTransformFeedback()
	{
		GetTransformFeedbackLayer()->End();
	}

	// TODO: glIsTransformFeedback

	void glGenTransformFeedbacks(GLsizei n, GLuint *ids)
	{
		GetTransformFeedbackLayer()->Create(n, as_array(ids));
	}

	void glPauseTransformFeedback()
	{
		GetTransformFeedbackLayer()->Pause();
	}

	void glResumeTransformFeedback()
	{
		GetTransformFeedbackLayer()->Resume();
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glBeginTransformFeedback);
DEFINE_PROCEDURE(glBindTransformFeedback);
DEFINE_PROCEDURE(glDeleteTransformFeedbacks);
DEFINE_PROCEDURE(glEndTransformFeedback);
DEFINE_PROCEDURE(glGenTransformFeedbacks);
DEFINE_PROCEDURE(glPauseTransformFeedback);
DEFINE_PROCEDURE(glResumeTransformFeedback);
