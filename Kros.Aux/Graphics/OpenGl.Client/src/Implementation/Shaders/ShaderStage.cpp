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

#include "ShaderStage.hpp"

#include "Implementation/OriginalGet.hpp"

using namespace std;

using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

ShaderStage::ShaderStage
(
	GLenum maxUniformComponentsName,
	GLenum maxAtomicCountersName,
	GLenum maxAtomicCounterBuffersName,
	GLenum maxTextureImageUnitsName,
	GLenum maxImageUniformsName
) :
	mMaxUniformComponentsName(maxUniformComponentsName),
	mMaxAtomicCountersName(maxAtomicCountersName),
	mMaxAtomicCounterBuffersName(maxAtomicCounterBuffersName),
	mMaxTextureImageUnitsName(maxTextureImageUnitsName),
	mMaxImageUniformsName(maxImageUniformsName)
{
}

GLint ShaderStage::GetMaxUniformComponents()
{
	GLint result;

	OriginalGet(mMaxUniformComponentsName, &result);
	return result;
}

GLint ShaderStage::GetMaxAtomicCounters()
{
	GLint result;

	OriginalGet(mMaxAtomicCountersName, &result);
	return result;
}

GLint ShaderStage::GetMaxAtomicCounterBuffers()
{
	GLint result;

	OriginalGet(mMaxAtomicCounterBuffersName, &result);
	return result;
}

GLint ShaderStage::GetMaxTextureImageUnits()
{
	GLint result;

	OriginalGet(mMaxTextureImageUnitsName, &result);
	return result;
}

GLint ShaderStage::GetMaxImageUniforms()
{
	GLint result;

	OriginalGet(mMaxImageUniformsName, &result);
	return result;
}
