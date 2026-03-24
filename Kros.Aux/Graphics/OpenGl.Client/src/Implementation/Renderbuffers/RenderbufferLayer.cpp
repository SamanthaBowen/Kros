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

#include "RenderbufferLayer.hpp"

#include "../Context.hpp"
#include "Originals/gl_core/Framebuffer.hpp"

using namespace std;
using namespace Kros::Utils;

using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

RenderbufferLayer::RenderbufferLayer(Context *context) :
	mContext(context),
	mCurrentRenderbuffer(0)
{
}

void RenderbufferLayer::CreateRenderbuffers(GLsizei n, GLuint (&out)[])
{
	Originals::gl_core::GenRenderbuffers(n, &out[0]);
}

void RenderbufferLayer::DeleteRenderbuffers(Utils::array_view<GLuint> renderbuffers)
{
	Originals::gl_core::DeleteRenderbuffers(renderbuffers.size(), renderbuffers.data());
}

RenderbufferTarget RenderbufferLayer::GetRenderbufferTarget(GLenum name)
{
	switch (name)
	{
		case GL_RENDERBUFFER:
			return GetRenderbufferTarget();
		default:
			mContext->PushError(GL_INVALID_ENUM);
			return RenderbufferTarget(nullptr);
	}
}
