/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_Aux_X11_Visual_hpp
#define Kros_Aux_X11_Visual_hpp

#include <unordered_map>

#include "Kros/Aux/X11/IdentifiedObject.hpp"
#include "Kros/Aux/X11/detail/PixelMask.hpp"
#include "Kros/Aux/X11/LowProtocol/Blob.hpp"

#include "VisualClass.hpp"
#include "VisualGlxInfo.hpp"

namespace Kros::Aux::X11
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

			void SetGlxInfo(const VisualGlxInfo &glxInfo);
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

			std::unique_ptr<VisualGlxInfo> mGlxInfo;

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
