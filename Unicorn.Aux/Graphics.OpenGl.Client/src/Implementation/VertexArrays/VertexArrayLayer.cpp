#include "VertexArrayLayer.hpp"

#include "../Context.hpp"
#include "Originals/gl_core.hpp"

using namespace std;
using namespace Unicorn::Utils;

using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

void VertexArrayLayer::Create(GLsizei n, GLuint (&out)[])
{
	Originals::gl_core::GenVertexArrays(n, &(out[0]));
}

void VertexArrayLayer::Delete(array_view<GLuint> vertexArrays)
{
	Originals::gl_core::DeleteVertexArrays(vertexArrays.size(), vertexArrays.data());
}
