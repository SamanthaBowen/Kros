#ifndef Unicorn_Aux_X11_Visuals_detail_VisualManager_hpp
#define Unicorn_Aux_X11_Visuals_detail_VisualManager_hpp

#include "Unicorn/Aux/X11/detail/ObjectManager.hpp"

#include "../Visual.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
namespace detail
{
	class VisualManager :
		ObjectManager<Visual>
	{
		public:
			Visual *GetVisual(uint32_t id);
		private:
			Visual *CreateVisual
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

	inline Visual *VisualManager::GetVisual(uint32_t id)
	{
		return GetObject(id);
	}
}
}
}
}

#endif
