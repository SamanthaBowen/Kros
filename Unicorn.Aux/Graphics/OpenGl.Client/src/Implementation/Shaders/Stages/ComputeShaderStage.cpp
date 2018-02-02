#include "ComputeShaderStage.hpp"

#include "Implementation/OriginalGet.hpp"

using namespace std;

using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

ComputeShaderStage::ComputeShaderStage() :
	ShaderStage
	(
		GL_MAX_COMPUTE_UNIFORM_COMPONENTS,
		GL_MAX_COMPUTE_ATOMIC_COUNTERS,
		GL_MAX_COMPUTE_ATOMIC_COUNTER_BUFFERS,
		GL_MAX_COMPUTE_TEXTURE_IMAGE_UNITS,
		GL_MAX_COMPUTE_IMAGE_UNIFORMS
	)
{
}
