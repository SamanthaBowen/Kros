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

#include "VertexShaderStage.hpp"

#include "Implementation/OriginalGet.hpp"

using namespace std;

using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

VertexShaderStage::VertexShaderStage() :
	ShaderStage
	(
		GL_MAX_VERTEX_UNIFORM_COMPONENTS,
		GL_MAX_VERTEX_ATOMIC_COUNTERS,
		GL_MAX_VERTEX_ATOMIC_COUNTER_BUFFERS,
		GL_MAX_VERTEX_TEXTURE_IMAGE_UNITS,
		GL_MAX_VERTEX_IMAGE_UNIFORMS
	)
{
}

GLint VertexShaderStage::GetMaxVertexAttributes()
{
	GLint result;

	OriginalGet(GL_MAX_VERTEX_ATTRIBS, &result);
	return result;
}

GLint VertexShaderStage::GetMaxUniformVectors()
{
	GLint result;

	OriginalGet(GL_MAX_VERTEX_UNIFORM_VECTORS, &result);
	return result;
}

GLint VertexShaderStage::GetMaxVaryingComponents()
{
	GLint result;

	OriginalGet(GL_MAX_VERTEX_VARYING_COMPONENTS_ARB, &result);
	return result;
}

GLint VertexShaderStage::GetMaxOutputComponents()
{
	GLint result;

	OriginalGet(GL_MAX_VERTEX_OUTPUT_COMPONENTS, &result);
	return result;
}
