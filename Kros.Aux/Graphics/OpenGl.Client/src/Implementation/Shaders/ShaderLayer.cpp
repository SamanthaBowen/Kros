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

#include "ShaderLayer.hpp"

#include <glm/gtc/matrix_transform.hpp>

#include "../Context.hpp"
#include "Implementation/OriginalGet.hpp"
#include "Originals/gl_core/Enable.hpp"
#include "Originals/gl_core/Get.hpp"
#include "Originals/gl_core/Program.hpp"
#include "Originals/gl_core/ProgramPipeline.hpp"
#include "Originals/gl_core/Shader.hpp"

using namespace std;
using namespace glm;

using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

ShaderLayer::ShaderLayer(Context *context) :
	mContext(context),
	ReservedUniformLocationsCount(0),
	mCurrentProgramId(0)
{
}

GLuint ShaderLayer::GetReservedUniformLocation(GLuint internalId)
{
	GLuint max;

	Originals::gl_core::GetIntegerv(GL_MAX_UNIFORM_LOCATIONS, reinterpret_cast<GLint*>(&max));
	return (max - 1) - internalId;
}

bool ShaderLayer::GetIsPointSizeEnabled()
{
	return Originals::gl_core::IsEnabled(GL_PROGRAM_POINT_SIZE);
}

void ShaderLayer::SetIsPointSizeEnabled(bool enabled)
{
	if (enabled)
		return Originals::gl_core::Enable(GL_PROGRAM_POINT_SIZE);
	else
		return Originals::gl_core::Disable(GL_PROGRAM_POINT_SIZE);
}

Shader ShaderLayer::CreateShader(GLenum shaderType)
{
	auto shaderId = Originals::gl_core::CreateShader(shaderType);

	while (mShaders.size() <= shaderId)
		mShaders.emplace_back();

	mShaders[shaderId].Sources = make_unique<vector<basic_string<GLchar>>>();

	return GetShader(shaderId);
}

void ShaderLayer::DeleteShader(Shader shader)
{
	mShaders[shader.Id].Sources = nullptr;
	Originals::gl_core::DeleteShader(shader.Id);
}

Program ShaderLayer::CreateProgram()
{
	return GetProgram(Originals::gl_core::CreateProgram());
}

void ShaderLayer::DeleteProgram(Program shader)
{
	Originals::gl_core::DeleteProgram(shader.Id);
}

Program ShaderLayer::GetCurrentProgram()
{
	return mCurrentProgramId;
}

void ShaderLayer::UseProgram(Program program)
{
	// TODO: Error check.

	Originals::gl_core::UseProgram(program.Id);
	Originals::gl_core::GetIntegerv(GL_CURRENT_PROGRAM, reinterpret_cast<GLint*>(&mCurrentProgramId));

	UpdateReservedUniforms();
}

void ShaderLayer::CreateProgramPipelines(GLsizei n, GLuint (&out)[])
{
	Originals::gl_core::GenProgramPipelines(n, &out[0]);
}

void ShaderLayer::DeleteProgramPipelines(Utils::array_view<GLuint> programPipelines)
{
	Originals::gl_core::DeleteProgramPipelines(programPipelines.size(), programPipelines.data());
}

void ShaderLayer::BindProgramPipeline(ProgramPipeline programPipeline)
{
	Originals::gl_core::BindProgramPipeline(programPipeline.Id);
}

GLuint ShaderLayer::GetMaxUniformLocations() const
{
	GLuint max;

	Originals::gl_core::GetIntegerv(GL_MAX_UNIFORM_LOCATIONS, reinterpret_cast<GLint*>(&max));
	return max - ReservedUniformLocationsCount;
}

GLuint ShaderLayer::GetMaxSubroutineUniformLocations() const
{
	GLuint max;

	Originals::gl_core::GetIntegerv(GL_MAX_SUBROUTINE_UNIFORM_LOCATIONS, reinterpret_cast<GLint*>(&max));
	return max - ReservedUniformLocationsCount;
}

GLuint ShaderLayer::GetMaxVaryingVectors() const
{
	GLuint result;

	Originals::gl_core::GetIntegerv(GL_MAX_VARYING_VECTORS, reinterpret_cast<GLint*>(&result));
	return result;
}

GLint ShaderLayer::GetMinTexelOffset() const
{
	GLint result;

	Originals::gl_core::GetIntegerv(GL_MIN_PROGRAM_TEXEL_OFFSET, &result);
	return result;
}

GLint ShaderLayer::GetMaxTexelOffset() const
{
	GLint result;

	Originals::gl_core::GetIntegerv(GL_MAX_PROGRAM_TEXEL_OFFSET, &result);
	return result;
}

GLint ShaderLayer::GetMaxCombinedAtomicCounters() const
{
	GLint max;

	OriginalGet(GL_MAX_COMBINED_ATOMIC_COUNTERS, &max);
	return max;
}

GLint ShaderLayer::GetMaxCombinedAtomicCounterBuffers() const
{
	GLint max;

	OriginalGet(GL_MAX_COMBINED_ATOMIC_COUNTER_BUFFERS, &max);
	return max;
}

GLint ShaderLayer::GetMaxCombinedTextureImageUnits() const
{
	GLint max;

	OriginalGet(GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS, &max);
	return max;
}

GLint ShaderLayer::GetMaxCombinedImageUniforms() const
{
	GLint max;

	OriginalGet(GL_MAX_COMBINED_IMAGE_UNIFORMS, &max);
	return max;
}

static void SetUniform(Program program, const GLchar *name, GLint value)
{
	if (program.Id != 0)
	{
		auto location = program.GetUniformLocation(name);

		if (location != -1)
			program.SetUniform(location, value);
	}
}

static void SetUniform(Program program, const GLchar *name, const mat4 &value)
{
	if (program.Id != 0)
	{
		auto location = program.GetUniformLocation(name);

		if (location != -1)
			program.SetUniform(location, value);
	}
}

void ShaderLayer::UpdateReservedUniforms()
{
	SetUniform(GetCurrentProgram(), "kros_FramebufferId", mContext->GetFramebufferLayer()->GetDrawFramebufferTarget().GetCurrent().Id);
}

void ShaderLayer::SetPostProjectionMatrix(const glm::mat4 &postProjectionMatrix)
{
	SetUniform(GetCurrentProgram(), "kros_PostProjectionMatrix", postProjectionMatrix);
}
