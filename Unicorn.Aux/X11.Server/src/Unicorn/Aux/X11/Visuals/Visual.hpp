#ifndef Unicorn_Aux_X11_Visual_hpp
#define Unicorn_Aux_X11_Visual_hpp

#include "Unicorn/Aux/X11/IdentifiedObject.hpp"
#include "VisualClass.hpp"

namespace Unicorn::Aux::X11
{
	namespace detail
	{
		template <typename Object>
		class ObjectManager;

		class VisualManager;
	}

	class Visual :
		public IdentifiedObject
	{
		friend class detail::ObjectManager<Visual>;
		friend class detail::VisualManager;

		protected:
			VisualClass mClass;
			uint8_t mBitsPerPixel;
			uint8_t mBitsPerRgbComponent;
			uint16_t mColormapSize;

			// Used by RgbVisual
			uint32_t mRedMask;
			uint32_t mGreenMask;
			uint32_t mBlueMask;

			Visual
			(
				uint32_t id,
				VisualClass class_,
				uint8_t bitsPerPixel,
				uint8_t bitsPerRgbComponent,
				uint16_t colormapSize,
				uint32_t redMask,
				uint32_t greenMask,
				uint32_t blueMask
			);
	};
}

#endif
