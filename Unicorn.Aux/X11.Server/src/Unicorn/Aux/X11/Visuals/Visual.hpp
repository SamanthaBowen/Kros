#ifndef Unicorn_Aux_X11_Visual_hpp
#define Unicorn_Aux_X11_Visual_hpp

#include "Unicorn/Aux/X11/IdentifiedObject.hpp"
#include "Unicorn/Aux/X11/detail/PixelMask.hpp"
#include "Unicorn/Aux/X11/LowProtocol/Blob.hpp"

#include "VisualClass.hpp"

namespace Unicorn::Aux::X11
{
	namespace detail
	{
		class VisualManager;

		template <typename Object>
		class ObjectManager;
	}

	namespace LowProtocol
	{
		class BlobWriter;
	}

	class Visual :
		public IdentifiedObject
	{
		friend class detail::ObjectManager<Visual>;
		friend class detail::VisualManager;

		public:
			void Write(LowProtocol::BlobWriter &writer);
		protected:
			VisualClass mClass;
			uint8_t mDepth;
			uint8_t mBitsPerRgbComponent;
			uint16_t mColormapSize;

			// Used by RgbVisual
			detail::PixelMask mRedMask;
			detail::PixelMask mGreenMask;
			detail::PixelMask mBlueMask;

			LowProtocol::Blob<4> mUnused;

			Visual
			(
				uint32_t id,
				VisualClass class_,
				uint8_t depth,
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
