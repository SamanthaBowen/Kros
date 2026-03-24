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

#include "GeometryShaderStage.hpp"

#include "Implementation/OriginalGet.hpp"

using namespace std;

using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

GeometryShaderStage::GeometryShaderStage() :
	ShaderStage
	(
		GL_MAX_GEOMETRY_UNIFORM_COMPONENTS,
		GL_MAX_GEOMETRY_ATOMIC_COUNTERS,
		GL_MAX_GEOMETRY_ATOMIC_COUNTER_BUFFERS,
		GL_MAX_GEOMETRY_TEXTURE_IMAGE_UNITS,
		GL_MAX_GEOMETRY_IMAGE_UNIFORMS
	)
{
}

GLint GeometryShaderStage::GetMaxInputComponents()
{
	GLint result;

	OriginalGet(GL_MAX_GEOMETRY_INPUT_COMPONENTS, &result);
	return result;
}

GLint GeometryShaderStage::GetMaxVaryingComponents()
{
	GLint result;

	OriginalGet(GL_MAX_GEOMETRY_VARYING_COMPONENTS_ARB, &result);
	return result;
}

GLint GeometryShaderStage::GetMaxOutputVertices()
{
	GLint result;

	OriginalGet(GL_MAX_GEOMETRY_OUTPUT_VERTICES, &result);
	return result;
}

GLint GeometryShaderStage::GetMaxOutputComponents()
{
	GLint result;

	OriginalGet(GL_MAX_GEOMETRY_OUTPUT_COMPONENTS, &result);
	return result;
}

GLint GeometryShaderStage::GetMaxTotalOutputComponents()
{
	GLint result;

	OriginalGet(GL_MAX_GEOMETRY_TOTAL_OUTPUT_COMPONENTS, &result);
	return result;
}
