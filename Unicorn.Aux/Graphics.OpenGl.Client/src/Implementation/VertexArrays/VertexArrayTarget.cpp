#include "VertexArrayTarget.hpp"

#include "Originals/gl_core/VertexArrayObject.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl;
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

void VertexArrayTarget::SetAttributeFormatF(GLuint attribIndex, GLint size, GLenum type, bool normalized, GLuint relativeOffset)
{
	Originals::gl_core::VertexAttribFormat(attribIndex, size, type, GLboolean(normalized), relativeOffset);
}

void VertexArrayTarget::SetAttributeFormatI(GLuint attribIndex, GLint size, GLenum type, GLuint relativeOffset)
{
	Originals::gl_core::VertexAttribIFormat(attribIndex, size, type, relativeOffset);
}

void VertexArrayTarget::SetAttributeFormatL(GLuint attribIndex, GLint size, GLenum type, GLuint relativeOffset)
{
	Originals::gl_core::VertexAttribLFormat(attribIndex, size, type, relativeOffset);
}

void VertexArrayTarget::SetAttributeBinding(GLuint attributeIndex, GLuint bindingIndex)
{
	Originals::gl_core::VertexAttribBinding(attributeIndex, bindingIndex);
}

void VertexArrayTarget::BindVertexBuffer(GLuint bindingIndex, BufferObject buffer, GLintptr offset, GLsizei stride)
{
	Originals::gl_core::BindVertexBuffer(bindingIndex, buffer.Id, offset, stride);
}

void VertexArrayTarget::SetAttributePointerF(GLuint index, GLint size, GLenum type, bool normalized, GLsizei stride, ptrdiff_t offset)
{
	Originals::gl_core::VertexAttribPointer(index, size, type, GLboolean(normalized), stride, (const void *)(offset));
}

void VertexArrayTarget::SetAttributePointerI(GLuint index, GLint size, GLenum type, GLsizei stride, ptrdiff_t offset)
{
	Originals::gl_core::VertexAttribIPointer(index, size, type, stride, (const void *)(offset));
}

void VertexArrayTarget::SetAttributePointerL(GLuint index, GLint size, GLenum type, GLsizei stride, ptrdiff_t offset)
{
	Originals::gl_core::VertexAttribLPointer(index, size, type, stride, (const void *)(offset));
}
