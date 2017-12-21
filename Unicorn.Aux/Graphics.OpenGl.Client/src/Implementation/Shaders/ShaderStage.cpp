#include "ShaderStage.hpp"

#include "Implementation/OriginalGet.hpp"

using namespace std;

using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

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
