#include "TessControlShaderStage.hpp"

#include "Implementation/OriginalGet.hpp"

using namespace std;

using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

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
