#include "TextureUnit.hpp"

#include "Originals/gl_core/Texture.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

void TextureUnit::SetCurrentSampler(Sampler sampler)
{
	Originals::gl_core::BindSampler(Id, sampler.Id);
}
