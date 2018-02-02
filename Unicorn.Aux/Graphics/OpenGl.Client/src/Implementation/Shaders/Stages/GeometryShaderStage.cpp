#include "GeometryShaderStage.hpp"

#include "Implementation/OriginalGet.hpp"

using namespace std;

using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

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
