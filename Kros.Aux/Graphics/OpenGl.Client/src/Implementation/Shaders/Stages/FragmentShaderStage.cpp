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

#include "FragmentShaderStage.hpp"

#include "Implementation/OriginalGet.hpp"

using namespace std;

using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

FragmentShaderStage::FragmentShaderStage() :
	ShaderStage
	(
		GL_MAX_FRAGMENT_UNIFORM_COMPONENTS,
		GL_MAX_FRAGMENT_ATOMIC_COUNTERS,
		GL_MAX_FRAGMENT_ATOMIC_COUNTER_BUFFERS,
		GL_MAX_TEXTURE_IMAGE_UNITS,
		GL_MAX_FRAGMENT_IMAGE_UNIFORMS
	)
{
}

GLint FragmentShaderStage::GetMaxInputComponents()
{
	GLint result;

	OriginalGet(GL_MAX_FRAGMENT_INPUT_COMPONENTS, &result);
	return result;
}

GLint FragmentShaderStage::GetMaxUniformVectors()
{
	GLint result;

	OriginalGet(GL_MAX_FRAGMENT_UNIFORM_VECTORS, &result);
	return result;
}
