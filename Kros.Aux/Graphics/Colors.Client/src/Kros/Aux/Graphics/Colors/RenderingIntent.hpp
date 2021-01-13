#ifndef Kros_Aux_Graphics_Colors_RenderingIntent_hpp
#define Kros_Aux_Graphics_Colors_RenderingIntent_hpp

namespace Kros::Aux::Graphics::Colors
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
