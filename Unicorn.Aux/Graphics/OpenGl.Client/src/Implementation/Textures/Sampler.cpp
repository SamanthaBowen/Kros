#include "Sampler.hpp"

#include "Originals/gl_core/Texture.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

void Sampler::SetParameter(GLenum pname, GLfloat value)
{
	Originals::gl_core::SamplerParameterf(Id, pname, value);
}

void Sampler::SetParameter(GLenum pname, GLint value)
{
	Originals::gl_core::SamplerParameteri(Id, pname, value);
}
