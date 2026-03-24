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

#ifndef Kros_Aux_Graphics_Colors_IccConverter_hpp
#define Kros_Aux_Graphics_Colors_IccConverter_hpp

#include "RenderingIntent.hpp"
#include "CiexyY.hpp"
#include "CieXYZ.hpp"
#include "Cmyk.hpp"
#include "Hsl.hpp"
#include "Hsv.hpp"
#include "Rgb.hpp"
#include "Color.hpp"
#include "Illuminants.hpp"
#include "IccTransform.hpp"

namespace Kros::Aux::Graphics::Colors
{
	class IccProfile;

	/*!
		\brief Converter between color space independent color and color space dependent color.

		\tparam Src Source color type.
		\tparam Dst Destination color type.
	*/
	template <typename Src, typename Dst>
	class IccConverter;

	template <typename Src>
	class IccConverter<Src, Color>
	{
		friend class IccProfile;

		private:
			IccTransform<Src, CieXYZ> mSrcToXyz;
		public:
			IccConverter(const IccConverter<Src, Color> &) = delete;
			IccConverter(IccConverter<Src, Color> &&obj) :
				mSrcToXyz(std::move(obj.mSrcToXyz))
			{
			}

			Color operator()(const Src &src) const
			{
				CieXYZ xyz = mSrcToXyz(src);

				xyz = xyz.Adapted(Illuminants::D50, Illuminants::D65);
				return xyz;
			}

			void operator()(const Src (&src)[], Color (&dst)[], size_t size) const
			{
				static_assert(sizeof(Color) == sizeof(CieXYZ));

				CieXYZ (&dstXyz)[] = *reinterpret_cast<CieXYZ(*)[]>(&dst);
				mSrcToXyz(src, dstXyz, size);

				for (size_t i = 0; i < size; ++i)
				{
					dstXyz[i] = dstXyz[i].Adapted(Illuminants::D50, Illuminants::D65);
					dst[i] = dstXyz[i];
				}
			}
		private:
			IccConverter(IccTransform<Src, CieXYZ> &&srcToXyz) :
				mSrcToXyz(std::move(srcToXyz))
			{
			}
	};

	template <typename Src>
	class IccConverter<Src, Colora>
	{
		friend class IccProfile;

		private:
			IccTransform<Src, CieXYZa> mSrcToXyz;
		public:
			IccConverter(const IccConverter<Src, Colora> &) = delete;
			IccConverter(IccConverter<Src, Colora> &&obj) :
				mSrcToXyz(std::move(obj.mSrcToXyz))
			{
			}

			Colora operator()(const Src &src) const
			{
				CieXYZa xyza = mSrcToXyz(src);

				xyza = xyza.Adapted(Illuminants::D50, Illuminants::D65);
				return xyza;
			}

			void operator()(const Src (&src)[], Colora (&dst)[], size_t size) const
			{
				static_assert(sizeof(Colora) == sizeof(CieXYZa));

				CieXYZa (&dstXyz)[] = *reinterpret_cast<CieXYZa(*)[]>(&dst);
				mSrcToXyz(src, dstXyz, size);

				for (size_t i = 0; i < size; ++i)
				{
					dstXyz[i] = dstXyz[i].Adapted(Illuminants::D50, Illuminants::D65);
					dst[i] = dstXyz[i];
				}
			}
		private:
			IccConverter(IccTransform<Src, CieXYZa> &&srcToXyz) :
				mSrcToXyz(std::move(srcToXyz))
			{
			}
	};

	template <typename Dst>
	class IccConverter<Color, Dst>
	{
		friend class IccProfile;

		private:
			IccTransform<CieXYZ, Dst> mXyzToDst;
		public:
			IccConverter(const IccConverter<Color, Dst> &) = delete;
			IccConverter(IccConverter<Color, Dst> &&obj) :
				mXyzToDst(std::move(obj.mXyzToDst))
			{
			}

			Dst operator()(const Color &src) const
			{
				CieXYZ xyz = src;

				xyz = xyz.Adapted(Illuminants::D65, Illuminants::D50);
				return mXyzToDst(xyz);
			}

			void operator()(const Color (&src)[], Dst (&dst)[], size_t size) const
			{
				for (size_t i = 0; i < size; ++i)
					dst[i] = operator()(src[i]);
			}
		private:
			IccConverter(IccTransform<CieXYZ, Dst> &&xyzToDst) :
				mXyzToDst(std::move(xyzToDst))
			{
			}
	};

	template <typename Dst>
	class IccConverter<Colora, Dst>
	{
		friend class IccProfile;

		private:
			IccTransform<CieXYZa, Dst> mXyzToDst;
		public:
			IccConverter(const IccConverter<Colora, Dst> &) = delete;
			IccConverter(IccConverter<Colora, Dst> &&obj) :
				mXyzToDst(std::move(obj.mXyzToDst))
			{
			}

			Dst operator()(const Colora &src) const
			{
				CieXYZa xyza = src;

				xyza = xyza.Adapted(Illuminants::D65, Illuminants::D50);
				return mXyzToDst(xyza);
			}

			void operator()(const Colora (&src)[], Dst (&dst)[], size_t size) const
			{
				for (size_t i = 0; i < size; ++i)
					dst[i] = operator()(src[i]);
			}
		private:
			IccConverter(IccTransform<CieXYZa, Dst> &&xyzToDst) :
				mXyzToDst(std::move(xyzToDst))
			{
			}
	};
}

#endif
