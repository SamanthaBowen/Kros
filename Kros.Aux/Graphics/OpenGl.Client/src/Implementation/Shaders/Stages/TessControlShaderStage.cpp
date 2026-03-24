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

#include "TessControlShaderStage.hpp"

#include "Implementation/OriginalGet.hpp"

using namespace std;

using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

TessControlShaderStage::TessControlShaderStage() :
	ShaderStage
	(
		GL_MAX_TESS_CONTROL_UNIFORM_COMPONENTS,
		GL_MAX_TESS_CONTROL_ATOMIC_COUNTERS,
		GL_MAX_TESS_CONTROL_ATOMIC_COUNTER_BUFFERS,
		GL_MAX_TESS_CONTROL_TEXTURE_IMAGE_UNITS,
		GL_MAX_TESS_CONTROL_IMAGE_UNIFORMS
	)
{
}

GLint TessControlShaderStage::GetMaxInputComponents()
{
	GLint result;

	OriginalGet(GL_MAX_TESS_CONTROL_INPUT_COMPONENTS, &result);
	return result;
}

GLint TessControlShaderStage::GetMaxTessPatchComponents()
{
	GLint result;

	OriginalGet(GL_MAX_TESS_PATCH_COMPONENTS, &result);
	return result;
}

GLint TessControlShaderStage::GetMaxOutputComponents()
{
	GLint result;

	OriginalGet(GL_MAX_TESS_CONTROL_OUTPUT_COMPONENTS, &result);
	return result;
}

GLint TessControlShaderStage::GetMaxTotalOutputComponents()
{
	GLint result;

	OriginalGet(GL_MAX_TESS_CONTROL_TOTAL_OUTPUT_COMPONENTS, &result);
	return result;
}
