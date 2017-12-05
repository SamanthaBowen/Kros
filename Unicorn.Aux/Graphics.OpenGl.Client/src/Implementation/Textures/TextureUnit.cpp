#include "TextureUnit.hpp"

#include "Originals/gl_core/Texture.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

void TextureUnit::SetCurrentSampler(Sampler sampler)
{
	Originals::gl_core::BindSampler(Id, sampler.Id);
}
