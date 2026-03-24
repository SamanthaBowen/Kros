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

#include "ViewportLayer.hpp"

#include "Implementation/OriginalGet.hpp"
#include "Originals/gl_core/Enable.hpp"
#include "Originals/gl_core/Viewport.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

GLint ViewportLayer::GetMaxViewports()
{
	GLint maxViewports;

	OriginalGet(GL_MAX_VIEWPORTS, &maxViewports);
	return maxViewports;
}

void ViewportLayer::SetClipControl(GLenum origin, GLenum depth)
{
	Originals::gl_core::ClipControl(origin, depth);
}

bool ViewportLayer::GetIsScissorTestEnabled()
{
	return Originals::gl_core::IsEnabled(GL_SCISSOR_TEST);
}

void ViewportLayer::SetIsScissorTestEnabled(bool enabled)
{
	if (enabled)
		Originals::gl_core::Enable(GL_SCISSOR_TEST);
	else
		Originals::gl_core::Disable(GL_SCISSOR_TEST);
}
