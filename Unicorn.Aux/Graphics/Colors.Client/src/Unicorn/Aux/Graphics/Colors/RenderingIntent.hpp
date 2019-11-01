#ifndef Unicorn_Aux_Graphics_Colors_RenderingIntent_hpp
#define Unicorn_Aux_Graphics_Colors_RenderingIntent_hpp

namespace Unicorn::Aux::Graphics::Colors
{
	enum class RenderingIntent
	{
		AbsoluteColorimetric,
		RelativeColorimetric,
		Perceptual,
		Saturation,
	};
}

#endif
