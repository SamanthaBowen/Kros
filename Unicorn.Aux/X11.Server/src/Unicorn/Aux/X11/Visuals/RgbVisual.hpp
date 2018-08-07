#ifndef Unicorn_Aux_X11_RgbVisual_hpp
#define Unicorn_Aux_X11_RgbVisual_hpp

#include "Visual.hpp"

namespace Unicorn::Aux::X11
{
	class RgbVisual :
		public Visual
	{
		friend class detail::ObjectManager<Visual>;
		friend class detail::VisualManager;

		protected:
			RgbVisual
			(
				uint32_t id,
				VisualClass class_,
				uint8_t bitsPerPixel,
				uint8_t bitsPerRgbComponent,
				uint16_t colormapSize,
				detail::PixelMask redMask,
				detail::PixelMask greenMask,
				detail::PixelMask blueMask,
				LowProtocol::Blob<4> &&unused
			);
	};
}

#endif
