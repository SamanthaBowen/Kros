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

#include "Sampler.hpp"

#include "Originals/gl_core/Texture.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

void Sampler::SetParameter(GLenum pname, GLfloat value)
{
	Originals::gl_core::SamplerParameterf(Id, pname, value);
}

void Sampler::SetParameter(GLenum pname, GLint value)
{
	Originals::gl_core::SamplerParameteri(Id, pname, value);
}
