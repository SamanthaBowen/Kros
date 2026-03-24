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

#ifndef Kros_XrUi_Graphics_RasterPicture_hpp
#define Kros_XrUi_Graphics_RasterPicture_hpp

#include <Kros/Utils/Geometry/BoostExtension/qvm_units.hpp>
#include <Kros/Aux/Graphics/Colors/Color.hpp>
#include <Kros/Aux/Graphics/Colors/Rgb.hpp>
#include <Kros/Aux/Graphics/Colors/IccProfile.hpp>
#include <Kros/Aux/Graphics/Colors/RenderingIntent.hpp>

#include "Picture.hpp"

namespace Kros::XrUi::Graphics
{
	//! \brief Base class of rasterized pictures.
	class RasterPicture :
		public Picture, private std::enable_shared_from_this<RasterPicture>
	{
		public:
			struct GamutTarget
			{
				const Aux::Graphics::Colors::IccProfile &IccProfile;
				Aux::Graphics::Colors::RenderingIntent RenderingIntent;

				inline GamutTarget(const Aux::Graphics::Colors::IccProfile &iccProfile, Aux::Graphics::Colors::RenderingIntent renderingIntent) :
					IccProfile(iccProfile),
					RenderingIntent(renderingIntent)
				{
				}
			};

			virtual std::optional<boost::qvm::vec<Length, 2>> GetPhysicalSize() const override;

			virtual std::optional<boost::qvm::vec<Density, 2>> GetPixelDensity() const = 0;

			//! \brief Get the width and height in pixels.
			virtual boost::qvm::vec<size_t, 2> GetResolution() const = 0;

			//! \brief Get the total pixel count.
			size_t GetPixelCount() const;

			//! \brief Fill the given buffer with the contents of this picture.
			virtual void FillBuffer(Aux::Graphics::Colors::Colora (&buffer)[]) const = 0;

			//! \brief Fill the given buffer with the contents of this picture converted to a color space dependent color type.
			virtual void FillBuffer(GamutTarget gamutTarget, Aux::Graphics::Colors::Rgba<uint8_t> (&buffer)[]) const;

			//! \brief Fill the given buffer with the contents of this picture converted to a color space dependent color type.
			virtual void FillBuffer(GamutTarget gamutTarget, Aux::Graphics::Colors::Rgba<uint16_t> (&buffer)[]) const;

			//! \brief Fill the given buffer with the contents of this picture converted to a color space dependent color type.
			virtual void FillBuffer(GamutTarget gamutTarget, Aux::Graphics::Colors::Rgba<float> (&buffer)[]) const;

			//! \brief Fill the given buffer with the contents of this picture converted to a color space dependent color type.
			virtual void FillBuffer(GamutTarget gamutTarget, Aux::Graphics::Colors::Rgb<uint8_t> (&buffer)[]) const;

			//! \brief Fill the given buffer with the contents of this picture converted to a color space dependent color type.
			virtual void FillBuffer(GamutTarget gamutTarget, Aux::Graphics::Colors::Rgb<uint16_t> (&buffer)[]) const;

			//! \brief Fill the given buffer with the contents of this picture converted to a color space dependent color type.
			virtual void FillBuffer(GamutTarget gamutTarget, Aux::Graphics::Colors::Rgb<float> (&buffer)[]) const;
		private:
			template <typename T>
			void FillBufferImpl(GamutTarget gamutTarget, T (&buffer)[]) const;
	};
}

#endif
