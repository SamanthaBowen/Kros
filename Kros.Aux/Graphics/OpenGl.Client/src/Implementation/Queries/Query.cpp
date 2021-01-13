#include "Query.hpp"

#include "Originals/gl_core/Query.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

void Query::WriteParameterToBufferInt(BufferObject buffer, GLenum pname, GLintptr offset)
{
	Originals::gl_core::GetQueryBufferObjectiv(Id, buffer.Id, pname, offset);
}

void Query::WriteParameterToBufferUint(BufferObject buffer, GLenum pname, GLintptr offset)
{
	Originals::gl_core::GetQueryBufferObjectuiv(Id, buffer.Id, pname, offset);
}

void Query::WriteParameterToBufferInt64(BufferObject buffer, GLenum pname, GLintptr offset)
{
	Originals::gl_core::GetQueryBufferObjecti64v(Id, buffer.Id, pname, offset);
}

void Query::WriteParameterToBufferUint64(BufferObject buffer, GLenum pname, GLintptr offset)
{
	Originals::gl_core::GetQueryBufferObjectui64v(Id, buffer.Id, pname, offset);
}
