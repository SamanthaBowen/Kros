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

#include "TransformFeedbackLayer.hpp"

#include "Originals/gl_core/TransformFeedback.hpp"

using namespace std;
using namespace Kros::Utils;

using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

void TransformFeedbackLayer::Create(GLsizei n, GLuint (&out)[])
{
	Originals::gl_core::GenTransformFeedbacks(n, &(out[0]));
}

void TransformFeedbackLayer::Delete(array_view<GLuint> transformFeedbacks)
{
	Originals::gl_core::DeleteTransformFeedbacks(transformFeedbacks.size(), transformFeedbacks.data());
}

void TransformFeedbackLayer::Begin(GLenum primitiveMode)
{
	Originals::gl_core::BeginTransformFeedback(primitiveMode);
}

void TransformFeedbackLayer::End()
{
	Originals::gl_core::EndTransformFeedback();
}

void TransformFeedbackLayer::Pause()
{
	Originals::gl_core::PauseTransformFeedback();
}

void TransformFeedbackLayer::Resume()
{
	Originals::gl_core::ResumeTransformFeedback();
}
