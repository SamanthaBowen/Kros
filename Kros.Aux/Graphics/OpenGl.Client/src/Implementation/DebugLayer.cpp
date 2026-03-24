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

#include "DebugLayer.hpp"

#include "Originals/gl_core.hpp"

using namespace std;

using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

bool DebugLayer::GetIsDebugOutputEnabled()
{
	return Originals::gl_core::IsEnabled(GL_DEBUG_OUTPUT);
}

void DebugLayer::SetIsDebugOutputEnabled(bool enabled)
{
	if (enabled)
		Originals::gl_core::Enable(GL_DEBUG_OUTPUT);
	else
		Originals::gl_core::Disable(GL_DEBUG_OUTPUT);
}

void DebugLayer::SetControl(GLenum source, GLenum type, GLenum severity, GLsizei count, const GLuint *ids, bool enabled)
{
	Originals::gl_core::DebugMessageControl(source, type, severity, count, ids, enabled ? GL_TRUE : GL_FALSE);
}

void DebugLayer::SetCallback(GLDEBUGPROC callback, const void *userParam)
{
	Originals::gl_core::DebugMessageCallback(callback, userParam);
}
