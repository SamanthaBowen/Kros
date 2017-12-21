#include "FragmentShaderStage.hpp"

#include "Implementation/OriginalGet.hpp"

using namespace std;

using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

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
