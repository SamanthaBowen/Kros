#include "ComputeDimension.hpp"

#include "Implementation/OriginalGet.hpp"

using namespace std;

using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

GLint ComputeDimension::GetMaxWorkGroupCount() const
{
	GLint result;

	OriginalGet(GL_MAX_COMPUTE_WORK_GROUP_COUNT, GLuint(mName), &result);
	return result;
}

GLint ComputeDimension::GetMaxWorkGroupSize() const
{
	GLint result;

	OriginalGet(GL_MAX_COMPUTE_WORK_GROUP_SIZE, GLuint(mName), &result);
	return result;
}
