#include "RenderbufferTarget.hpp"

#include <cassert>
#include <iostream>

#include "Implementation/OriginalGet.hpp"
#include "Originals/gl_core/Framebuffer.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

Renderbuffer RenderbufferTarget::GetCurrent()
{
	if (mCurrent)
		return Renderbuffer(*mCurrent);
	else
	{
		GLuint renderbuffer;
		OriginalGet(mBindingName, &renderbuffer);
		return Renderbuffer(renderbuffer);
	}
}

void RenderbufferTarget::SetCurrent(Renderbuffer renderbuffer)
{
	Originals::gl_core::BindRenderbuffer(Name, renderbuffer.Id);

	if (mCurrent)
		OriginalGet(mBindingName, mCurrent);
}
