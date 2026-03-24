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

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Utils::Plusplus;

using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

static inline FramebufferLayer *GetFramebufferLayer()
{
	return Context::GetCurrent()->GetFramebufferLayer();
}

static inline RenderbufferLayer *GetRenderbufferLayer()
{
	return Context::GetCurrent()->GetRenderbufferLayer();
}

static inline Renderbuffer GetRenderbuffer(GLuint id)
{
	return GetRenderbufferLayer()->GetRenderbuffer(id);
}

static inline RenderbufferTarget GetRenderbufferTarget(GLenum name)
{
	return GetRenderbufferLayer()->GetRenderbufferTarget(name);
}

extern "C"
{
	void glGenRenderbuffers(GLsizei n, GLuint *renderbuffers)
	{
		GetRenderbufferLayer()->CreateRenderbuffers(n, as_array(renderbuffers));
	}

	void glDeleteRenderbuffers(GLsizei n, const GLuint *renderbuffers)
	{
		GetRenderbufferLayer()->DeleteRenderbuffers(array_view(renderbuffers, n));
	}

	void glBindRenderbuffer(GLenum target, GLuint renderbuffer)
	{
		GetRenderbufferTarget(target).SetCurrent(GetRenderbuffer(renderbuffer));
	}

	void glFramebufferRenderbuffer(GLenum target, GLenum attachment, GLenum renderbuffertarget, GLuint renderbuffer)
	{
		GetFramebufferLayer()->GetFramebufferTarget(target)
			.AttachRenderbuffer
			(
				attachment,
				GetRenderbufferTarget(renderbuffertarget),
				GetRenderbuffer(renderbuffer)
			);
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glGenRenderbuffers);
DEFINE_PROCEDURE(glDeleteRenderbuffers);
DEFINE_PROCEDURE(glBindRenderbuffer);
DEFINE_PROCEDURE(glFramebufferRenderbuffer);
