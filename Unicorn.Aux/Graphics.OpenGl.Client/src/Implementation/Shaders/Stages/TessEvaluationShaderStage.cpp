#include "TessEvaluationShaderStage.hpp"

#include "Implementation/OriginalGet.hpp"

using namespace std;

using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

TessEvaluationShaderStage::TessEvaluationShaderStage() :
	ShaderStage
	(
		GL_MAX_TESS_EVALUATION_UNIFORM_COMPONENTS,
		GL_MAX_TESS_EVALUATION_ATOMIC_COUNTERS,
		GL_MAX_TESS_EVALUATION_ATOMIC_COUNTER_BUFFERS,
		GL_MAX_TESS_EVALUATION_TEXTURE_IMAGE_UNITS,
		GL_MAX_TESS_EVALUATION_IMAGE_UNIFORMS
	)
{
}

GLint TessEvaluationShaderStage::GetMaxInputComponents()
{
	GLint result;

	OriginalGet(GL_MAX_TESS_EVALUATION_INPUT_COMPONENTS, &result);
	return result;
}

GLint TessEvaluationShaderStage::GetMaxOutputComponents()
{
	GLint result;

	OriginalGet(GL_MAX_TESS_EVALUATION_OUTPUT_COMPONENTS, &result);
	return result;
}
