#include "VertexArrayTarget.hpp"

#include "Originals/gl_core/VertexArrayObject.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

void VertexArrayTarget::Bind(VertexArray vertexArray)
{
	Originals::gl_core::BindVertexArray(vertexArray.Id);
}

void VertexArrayTarget::EnableAttributeArray(GLuint attributeArray)
{
	Originals::gl_core::EnableVertexAttribArray(attributeArray);
}

void VertexArrayTarget::DisableAttributeArray(GLuint attributeArray)
{
	Originals::gl_core::DisableVertexAttribArray(attributeArray);
}
