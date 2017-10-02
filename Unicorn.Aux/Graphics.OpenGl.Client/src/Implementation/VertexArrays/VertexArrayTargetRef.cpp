#include "VertexArrayTargetRef.hpp"

#include "Originals/gl_core.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

void VertexArrayTargetRef::Bind(VertexArrayRef vertexArray)
{
	Originals::gl_core::BindVertexArray(vertexArray.Id);
}

void VertexArrayTargetRef::EnableAttributeArray(GLuint attributeArray)
{
	Originals::gl_core::EnableVertexAttribArray(attributeArray);
}

void VertexArrayTargetRef::DisableAttributeArray(GLuint attributeArray)
{
	Originals::gl_core::DisableVertexAttribArray(attributeArray);
}
