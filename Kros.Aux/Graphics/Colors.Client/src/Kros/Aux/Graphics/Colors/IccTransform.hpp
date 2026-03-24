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

#ifndef Kros_Aux_Graphics_Colors_IccTransform_hpp
#define Kros_Aux_Graphics_Colors_IccTransform_hpp

#include "CiexyY.hpp"
#include "CieXYZ.hpp"
#include "Cmyk.hpp"
#include "Hsl.hpp"
#include "Hsv.hpp"
#include "Rgb.hpp"
#include "Bgr.hpp"
#include "Color.hpp"
#include "RenderingIntent.hpp"

namespace Kros::Aux::Graphics::Colors
{
	class IccProfile;

	/*!
		\brief Transformer of colors between color spaces.

		\tparam Src Source color type.
		\tparam Dst Destination color type.
	*/
	template <typename Src, typename Dst>
	class IccTransform
	{
		public:
			IccTransform
			(
				const IccProfile &src, const IccProfile &dst,
				RenderingIntent renderingIntent
			);

			IccTransform(const IccTransform &) = delete;
			IccTransform(IccTransform &&obj);

			~IccTransform();

			Dst operator()(const Src &src) const;
			void operator()(const Src (&src)[], Dst (&dst)[], size_t size) const;
		private:
			void *mLcmsHandle;
	};

	// RGB<float>
	extern template class IccTransform<Rgb<float>, Rgb<float>>;
	extern template class IccTransform<Rgb<float>, Rgb<uint8_t>>;
	extern template class IccTransform<Rgb<float>, Rgb<uint16_t>>;
	extern template class IccTransform<Rgb<float>, Bgr<float>>;
	extern template class IccTransform<Rgb<float>, Bgr<uint8_t>>;
	extern template class IccTransform<Rgb<float>, Bgr<uint16_t>>;
	extern template class IccTransform<Rgb<float>, CieXYZ>;
	extern template class IccTransform<Rgb<float>, Rgba<float>>;
	extern template class IccTransform<Rgb<float>, Rgba<uint8_t>>;
	extern template class IccTransform<Rgb<float>, Rgba<uint16_t>>;
	extern template class IccTransform<Rgb<float>, CieXYZa>;

	// RGB<uint8>
	extern template class IccTransform<Rgb<uint8_t>, Rgb<float>>;
	extern template class IccTransform<Rgb<uint8_t>, Rgb<uint8_t>>;
	extern template class IccTransform<Rgb<uint8_t>, Rgb<uint16_t>>;
	extern template class IccTransform<Rgb<uint8_t>, Bgr<float>>;
	extern template class IccTransform<Rgb<uint8_t>, Bgr<uint8_t>>;
	extern template class IccTransform<Rgb<uint8_t>, Bgr<uint16_t>>;
	extern template class IccTransform<Rgb<uint8_t>, CieXYZ>;
	extern template class IccTransform<Rgb<uint8_t>, Rgba<float>>;
	extern template class IccTransform<Rgb<uint8_t>, Rgba<uint8_t>>;
	extern template class IccTransform<Rgb<uint8_t>, Rgba<uint16_t>>;
	extern template class IccTransform<Rgb<uint8_t>, CieXYZa>;

	// RGB<uint16>
	extern template class IccTransform<Rgb<uint16_t>, Rgb<float>>;
	extern template class IccTransform<Rgb<uint16_t>, Rgb<uint8_t>>;
	extern template class IccTransform<Rgb<uint16_t>, Rgb<uint16_t>>;
	extern template class IccTransform<Rgb<uint16_t>, Bgr<float>>;
	extern template class IccTransform<Rgb<uint16_t>, Bgr<uint8_t>>;
	extern template class IccTransform<Rgb<uint16_t>, Bgr<uint16_t>>;
	extern template class IccTransform<Rgb<uint16_t>, CieXYZ>;
	extern template class IccTransform<Rgb<uint16_t>, Rgba<float>>;
	extern template class IccTransform<Rgb<uint16_t>, Rgba<uint8_t>>;
	extern template class IccTransform<Rgb<uint16_t>, Rgba<uint16_t>>;
	extern template class IccTransform<Rgb<uint16_t>, CieXYZa>;

	// RGBA<float>
	extern template class IccTransform<Rgba<float>, Rgb<float>>;
	extern template class IccTransform<Rgba<float>, Rgb<uint8_t>>;
	extern template class IccTransform<Rgba<float>, Rgb<uint16_t>>;
	extern template class IccTransform<Rgba<float>, Bgr<float>>;
	extern template class IccTransform<Rgba<float>, Bgr<uint8_t>>;
	extern template class IccTransform<Rgba<float>, Bgr<uint16_t>>;
	extern template class IccTransform<Rgba<float>, CieXYZ>;
	extern template class IccTransform<Rgba<float>, Rgba<float>>;
	extern template class IccTransform<Rgba<float>, Rgba<uint8_t>>;
	extern template class IccTransform<Rgba<float>, Rgba<uint16_t>>;
	extern template class IccTransform<Rgba<float>, CieXYZa>;

	// RGBA<uint8>
	extern template class IccTransform<Rgba<uint8_t>, Rgb<float>>;
	extern template class IccTransform<Rgba<uint8_t>, Rgb<uint8_t>>;
	extern template class IccTransform<Rgba<uint8_t>, Rgb<uint16_t>>;
	extern template class IccTransform<Rgba<uint8_t>, Bgr<float>>;
	extern template class IccTransform<Rgba<uint8_t>, Bgr<uint8_t>>;
	extern template class IccTransform<Rgba<uint8_t>, Bgr<uint16_t>>;
	extern template class IccTransform<Rgba<uint8_t>, CieXYZ>;
	extern template class IccTransform<Rgba<uint8_t>, Rgba<float>>;
	extern template class IccTransform<Rgba<uint8_t>, Rgba<uint8_t>>;
	extern template class IccTransform<Rgba<uint8_t>, Rgba<uint16_t>>;
	extern template class IccTransform<Rgba<uint8_t>, CieXYZa>;

	// RGBA<uint16>
	extern template class IccTransform<Rgba<uint16_t>, Rgb<float>>;
	extern template class IccTransform<Rgba<uint16_t>, Rgb<uint8_t>>;
	extern template class IccTransform<Rgba<uint16_t>, Rgb<uint16_t>>;
	extern template class IccTransform<Rgba<uint16_t>, Bgr<float>>;
	extern template class IccTransform<Rgba<uint16_t>, Bgr<uint8_t>>;
	extern template class IccTransform<Rgba<uint16_t>, Bgr<uint16_t>>;
	extern template class IccTransform<Rgba<uint16_t>, CieXYZ>;
	extern template class IccTransform<Rgba<uint16_t>, Rgba<float>>;
	extern template class IccTransform<Rgba<uint16_t>, Rgba<uint8_t>>;
	extern template class IccTransform<Rgba<uint16_t>, Rgba<uint16_t>>;
	extern template class IccTransform<Rgba<uint16_t>, CieXYZa>;

	// BGR<float>
	extern template class IccTransform<Bgr<float>, Rgb<float>>;
	extern template class IccTransform<Bgr<float>, Rgb<uint8_t>>;
	extern template class IccTransform<Bgr<float>, Rgb<uint16_t>>;
	extern template class IccTransform<Bgr<float>, Bgr<float>>;
	extern template class IccTransform<Bgr<float>, Bgr<uint8_t>>;
	extern template class IccTransform<Bgr<float>, Bgr<uint16_t>>;
	extern template class IccTransform<Bgr<float>, CieXYZ>;
	extern template class IccTransform<Bgr<float>, Rgba<float>>;
	extern template class IccTransform<Bgr<float>, Rgba<uint8_t>>;
	extern template class IccTransform<Bgr<float>, Rgba<uint16_t>>;
	extern template class IccTransform<Bgr<float>, CieXYZa>;

	// BGR<uint8>
	extern template class IccTransform<Bgr<uint8_t>, Rgb<float>>;
	extern template class IccTransform<Bgr<uint8_t>, Rgb<uint8_t>>;
	extern template class IccTransform<Bgr<uint8_t>, Rgb<uint16_t>>;
	extern template class IccTransform<Bgr<uint8_t>, Bgr<float>>;
	extern template class IccTransform<Bgr<uint8_t>, Bgr<uint8_t>>;
	extern template class IccTransform<Bgr<uint8_t>, Bgr<uint16_t>>;
	extern template class IccTransform<Bgr<uint8_t>, CieXYZ>;
	extern template class IccTransform<Bgr<uint8_t>, Rgba<float>>;
	extern template class IccTransform<Bgr<uint8_t>, Rgba<uint8_t>>;
	extern template class IccTransform<Bgr<uint8_t>, Rgba<uint16_t>>;
	extern template class IccTransform<Bgr<uint8_t>, CieXYZa>;

	// BGR<uint16>
	extern template class IccTransform<Bgr<uint16_t>, Rgb<float>>;
	extern template class IccTransform<Bgr<uint16_t>, Rgb<uint8_t>>;
	extern template class IccTransform<Bgr<uint16_t>, Rgb<uint16_t>>;
	extern template class IccTransform<Bgr<uint16_t>, Bgr<float>>;
	extern template class IccTransform<Bgr<uint16_t>, Bgr<uint8_t>>;
	extern template class IccTransform<Bgr<uint16_t>, Bgr<uint16_t>>;
	extern template class IccTransform<Bgr<uint16_t>, CieXYZ>;
	extern template class IccTransform<Bgr<uint16_t>, Rgba<float>>;
	extern template class IccTransform<Bgr<uint16_t>, Rgba<uint8_t>>;
	extern template class IccTransform<Bgr<uint16_t>, Rgba<uint16_t>>;
	extern template class IccTransform<Bgr<uint16_t>, CieXYZa>;

	// BGRA<float>
	extern template class IccTransform<Bgra<float>, Rgb<float>>;
	extern template class IccTransform<Bgra<float>, Rgb<uint8_t>>;
	extern template class IccTransform<Bgra<float>, Rgb<uint16_t>>;
	extern template class IccTransform<Bgra<float>, Bgr<float>>;
	extern template class IccTransform<Bgra<float>, Bgr<uint8_t>>;
	extern template class IccTransform<Bgra<float>, Bgr<uint16_t>>;
	extern template class IccTransform<Bgra<float>, CieXYZ>;
	extern template class IccTransform<Bgra<float>, Rgba<float>>;
	extern template class IccTransform<Bgra<float>, Rgba<uint8_t>>;
	extern template class IccTransform<Bgra<float>, Rgba<uint16_t>>;
	extern template class IccTransform<Bgra<float>, Bgra<float>>;
	extern template class IccTransform<Bgra<float>, Bgra<uint8_t>>;
	extern template class IccTransform<Bgra<float>, Bgra<uint16_t>>;
	extern template class IccTransform<Bgra<float>, CieXYZa>;

	// BGRA<uint8>
	extern template class IccTransform<Bgra<uint8_t>, Rgb<float>>;
	extern template class IccTransform<Bgra<uint8_t>, Rgb<uint8_t>>;
	extern template class IccTransform<Bgra<uint8_t>, Rgb<uint16_t>>;
	extern template class IccTransform<Bgra<uint8_t>, Bgr<float>>;
	extern template class IccTransform<Bgra<uint8_t>, Bgr<uint8_t>>;
	extern template class IccTransform<Bgra<uint8_t>, Bgr<uint16_t>>;
	extern template class IccTransform<Bgra<uint8_t>, CieXYZ>;
	extern template class IccTransform<Bgra<uint8_t>, Rgba<float>>;
	extern template class IccTransform<Bgra<uint8_t>, Rgba<uint8_t>>;
	extern template class IccTransform<Bgra<uint8_t>, Rgba<uint16_t>>;
	extern template class IccTransform<Bgra<uint8_t>, Bgra<float>>;
	extern template class IccTransform<Bgra<uint8_t>, Bgra<uint8_t>>;
	extern template class IccTransform<Bgra<uint8_t>, Bgra<uint16_t>>;
	extern template class IccTransform<Bgra<uint8_t>, CieXYZa>;

	// BGRA<uint16>
	extern template class IccTransform<Bgra<uint16_t>, Rgb<float>>;
	extern template class IccTransform<Bgra<uint16_t>, Rgb<uint8_t>>;
	extern template class IccTransform<Bgra<uint16_t>, Rgb<uint16_t>>;
	extern template class IccTransform<Bgra<uint16_t>, Bgr<float>>;
	extern template class IccTransform<Bgra<uint16_t>, Bgr<uint8_t>>;
	extern template class IccTransform<Bgra<uint16_t>, Bgr<uint16_t>>;
	extern template class IccTransform<Bgra<uint16_t>, CieXYZ>;
	extern template class IccTransform<Bgra<uint16_t>, Rgba<float>>;
	extern template class IccTransform<Bgra<uint16_t>, Rgba<uint8_t>>;
	extern template class IccTransform<Bgra<uint16_t>, Rgba<uint16_t>>;
	extern template class IccTransform<Bgra<uint16_t>, Bgra<float>>;
	extern template class IccTransform<Bgra<uint16_t>, Bgra<uint8_t>>;
	extern template class IccTransform<Bgra<uint16_t>, Bgra<uint16_t>>;
	extern template class IccTransform<Bgra<uint16_t>, CieXYZa>;

	// XYZ
	extern template class IccTransform<CieXYZ, Rgb<float>>;
	extern template class IccTransform<CieXYZ, Rgb<uint8_t>>;
	extern template class IccTransform<CieXYZ, Rgb<uint16_t>>;
	extern template class IccTransform<CieXYZ, Bgr<float>>;
	extern template class IccTransform<CieXYZ, Bgr<uint8_t>>;
	extern template class IccTransform<CieXYZ, Bgr<uint16_t>>;
	extern template class IccTransform<CieXYZ, CieXYZ>;
	extern template class IccTransform<CieXYZ, Rgba<float>>;
	extern template class IccTransform<CieXYZ, Rgba<uint8_t>>;
	extern template class IccTransform<CieXYZ, Rgba<uint16_t>>;
	extern template class IccTransform<CieXYZ, CieXYZa>;

	// XYZA
	//extern template class IccTransform<CieXYZa, Rgb<float>>;
	//extern template class IccTransform<CieXYZa, Rgb<uint8_t>>;
	//extern template class IccTransform<CieXYZa, Rgb<uint16_t>>;
	//extern template class IccTransform<CieXYZa, Bgr<float>>;
	//extern template class IccTransform<CieXYZa, Bgr<uint8_t>>;
	//extern template class IccTransform<CieXYZa, Bgr<uint16_t>>;
	//extern template class IccTransform<CieXYZa, CieXYZ>;
	extern template class IccTransform<CieXYZa, Rgba<float>>;
	extern template class IccTransform<CieXYZa, Rgba<uint8_t>>;
	extern template class IccTransform<CieXYZa, Rgba<uint16_t>>;
	extern template class IccTransform<CieXYZa, CieXYZa>;
}

#endif
