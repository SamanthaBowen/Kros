#ifndef Unicorn_Aux_X11_Visuals_detail_VisualManager_hpp
#define Unicorn_Aux_X11_Visuals_detail_VisualManager_hpp

#include "Unicorn/Aux/X11/detail/ObjectManager.hpp"
#include "Unicorn/Aux/X11/LowProtocol/Blob.hpp"

#include "../Visual.hpp"

namespace Unicorn::Aux::X11
{
	class Server;

	namespace detail
	{
		class VisualManager :
			ObjectManager<Visual>
		{
			friend class X11::Server;

			public:
				VisualManager();

				Visual *GetVisual(uint32_t id);
			private:
				Visual *CreateVisual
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
}

#endif
