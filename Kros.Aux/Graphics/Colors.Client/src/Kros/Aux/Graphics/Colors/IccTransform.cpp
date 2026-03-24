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

#include "IccTransform.hpp"

#include <lcms2.h>

#include "IccProfile.hpp"
#include "detail/color_model_traits.hpp"
#include "detail/channel_access.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::Aux::Graphics::Colors::detail;

namespace
{
	template <typename T>
	extern uint32_t LcmsFormat;

	#define DEFINE_FORMAT(krosType, lcmsFormat) \
		template <> \
		constexpr uint32_t LcmsFormat< krosType > = \
		lcmsFormat

	DEFINE_FORMAT(Rgb<float>, TYPE_RGB_FLT);
	DEFINE_FORMAT(Rgb<uint8_t>, TYPE_RGB_8);
	DEFINE_FORMAT(Rgb<uint16_t>, TYPE_RGB_16);
	DEFINE_FORMAT(Rgba<float>, TYPE_RGBA_FLT);
	DEFINE_FORMAT(Rgba<uint8_t>, TYPE_RGBA_8);
	DEFINE_FORMAT(Rgba<uint16_t>, TYPE_RGBA_16);

	DEFINE_FORMAT(Bgr<float>, TYPE_BGR_FLT);
	DEFINE_FORMAT(Bgr<uint8_t>, TYPE_BGR_8);
	DEFINE_FORMAT(Bgr<uint16_t>, TYPE_BGR_16);
	DEFINE_FORMAT(Bgra<float>, TYPE_BGRA_FLT);
	DEFINE_FORMAT(Bgra<uint8_t>, TYPE_BGRA_8);
	DEFINE_FORMAT(Bgra<uint16_t>, TYPE_BGRA_16);

	DEFINE_FORMAT(Cmyk<float>, TYPE_CMYK_FLT);
	DEFINE_FORMAT(Cmyk<uint8_t>, TYPE_CMYK_8);
	DEFINE_FORMAT(Cmyk<uint16_t>, TYPE_CMYK_16);
	DEFINE_FORMAT(Cmyka<uint8_t>, TYPE_CMYKA_8);
	DEFINE_FORMAT(CieXYZ, TYPE_XYZ_FLT);

	constexpr uint32_t LcmsIntent(RenderingIntent renderingIntent)
	{
		switch (renderingIntent)
		{
			case RenderingIntent::AbsoluteColorimetric:
				return INTENT_ABSOLUTE_COLORIMETRIC;
			case RenderingIntent::Perceptual:
				return INTENT_PERCEPTUAL;
			case RenderingIntent::RelativeColorimetric:
				return INTENT_RELATIVE_COLORIMETRIC;
			case RenderingIntent::Saturation:
				return INTENT_SATURATION;
		}
	}

	template <typename Src, typename Dst>
	struct TransformImpl
	{
		static void *Create(void *src, void *dst, RenderingIntent renderingIntent)
		{
			return
				cmsCreateTransform
				(
					src, LcmsFormat<Src>,
					dst, LcmsFormat<Dst>,
					LcmsIntent(renderingIntent),
					0
				);
		}

		static void Apply(void *transform, const Src (&src)[], Dst (&dst)[], size_t size)
		{
			cmsDoTransform(transform, &src, &dst, size);
		}
	};

	template <typename Src>
	struct TransformImpl<Src, CieXYZa>
	{
		static void *Create(void *src, void *dst, RenderingIntent renderingIntent)
		{
			return
				cmsCreateTransform
				(
					src, LcmsFormat<typename color_model_traits<Src>::without_alpha>,
					dst, LcmsFormat<CieXYZ>,
					LcmsIntent(renderingIntent),
					0
				);
		}

		static void Apply(void *transform, const Src (&src)[], CieXYZa (&dst)[], size_t size)
		{
			for (size_t i = 0; i < size; ++i)
			{
				cmsDoTransform(transform, &src[i], &dst[i], 1);
				A(dst[i]) = A(src[i]);
			}
		}
	};

	template <typename Dst>
	struct TransformImpl<CieXYZa, Dst>
	{
		static void *Create(void *src, void *dst, RenderingIntent renderingIntent)
		{
			return
				cmsCreateTransform
				(
					src, LcmsFormat<CieXYZ>,
					dst, LcmsFormat<typename color_model_traits<Dst>::without_alpha>,
					LcmsIntent(renderingIntent),
					0
				);
		}

		static void Apply(void *transform, const CieXYZa (&src)[], Dst (&dst)[], size_t size)
		{
			for (size_t i = 0; i < size; ++i)
			{
				cmsDoTransform(transform, &src[i], &dst[i], 1);
				A(dst[i]) = A(src[i]);
			}
		}
	};

	template <>
	struct TransformImpl<CieXYZa, CieXYZa>
	{
		static void *Create(void *src, void *dst, RenderingIntent renderingIntent)
		{
			return
				cmsCreateTransform
				(
					src, LcmsFormat<CieXYZ>,
					dst, LcmsFormat<CieXYZ>,
					LcmsIntent(renderingIntent),
					0
				);
		}

		static void Apply(void *transform, const CieXYZa (&src)[], CieXYZa (&dst)[], size_t size)
		{
			for (size_t i = 0; i < size; ++i)
			{
				cmsDoTransform(transform, &src[i], &dst[i], 1);
				dst[i].A = src[i].A;
			}
		}
	};
}

template <typename Src, typename Dst>
IccTransform<Src, Dst>::IccTransform
(
	const IccProfile &src, const IccProfile &dst,
	RenderingIntent renderingIntent
)
{
	mLcmsHandle = TransformImpl<Src, Dst>::Create(src.mLcmsHandle, dst.mLcmsHandle, renderingIntent);
}

template <typename Src, typename Dst>
IccTransform<Src, Dst>::IccTransform(IccTransform &&obj) :
	mLcmsHandle(exchange(obj.mLcmsHandle, nullptr))
{
}

template <typename Src, typename Dst>
IccTransform<Src, Dst>::~IccTransform()
{
	if (mLcmsHandle)
		cmsDeleteTransform(mLcmsHandle);
}

template <typename Src, typename Dst>
Dst IccTransform<Src, Dst>::operator()(const Src &src) const
{
	Dst dst;

	operator()
	(
		*reinterpret_cast<const Src(*)[]>(&src),
		*reinterpret_cast<Dst(*)[]>(&dst),
		1
	);
	return dst;
}

template <typename Src, typename Dst>
void IccTransform<Src, Dst>::operator()(const Src (&src)[], Dst (&dst)[], size_t size) const
{
	TransformImpl<Src, Dst>::Apply(mLcmsHandle, src, dst, size);
}

namespace Kros::Aux::Graphics::Colors
{
	// RGB
	template class IccTransform<Rgb<float>, Rgb<float>>;
	template class IccTransform<Rgb<float>, Rgb<uint8_t>>;
	template class IccTransform<Rgb<float>, Rgb<uint16_t>>;
	template class IccTransform<Rgb<float>, Bgr<float>>;
	template class IccTransform<Rgb<float>, Bgr<uint8_t>>;
	template class IccTransform<Rgb<float>, Bgr<uint16_t>>;
	template class IccTransform<Rgb<float>, CieXYZ>;
	template class IccTransform<Rgb<float>, Rgba<float>>;
	template class IccTransform<Rgb<float>, Rgba<uint8_t>>;
	template class IccTransform<Rgb<float>, Rgba<uint16_t>>;
	template class IccTransform<Rgb<float>, CieXYZa>;
	template class IccTransform<Rgb<uint8_t>, Rgb<float>>;
	template class IccTransform<Rgb<uint8_t>, Rgb<uint8_t>>;
	template class IccTransform<Rgb<uint8_t>, Rgb<uint16_t>>;
	template class IccTransform<Rgb<uint8_t>, Bgr<float>>;
	template class IccTransform<Rgb<uint8_t>, Bgr<uint8_t>>;
	template class IccTransform<Rgb<uint8_t>, Bgr<uint16_t>>;
	template class IccTransform<Rgb<uint8_t>, CieXYZ>;
	template class IccTransform<Rgb<uint8_t>, Rgba<float>>;
	template class IccTransform<Rgb<uint8_t>, Rgba<uint8_t>>;
	template class IccTransform<Rgb<uint8_t>, Rgba<uint16_t>>;
	template class IccTransform<Rgb<uint8_t>, CieXYZa>;
	template class IccTransform<Rgb<uint16_t>, Rgb<float>>;
	template class IccTransform<Rgb<uint16_t>, Rgb<uint8_t>>;
	template class IccTransform<Rgb<uint16_t>, Rgb<uint16_t>>;
	template class IccTransform<Rgb<uint16_t>, Bgr<float>>;
	template class IccTransform<Rgb<uint16_t>, Bgr<uint8_t>>;
	template class IccTransform<Rgb<uint16_t>, Bgr<uint16_t>>;
	template class IccTransform<Rgb<uint16_t>, CieXYZ>;
	template class IccTransform<Rgb<uint16_t>, Rgba<float>>;
	template class IccTransform<Rgb<uint16_t>, Rgba<uint8_t>>;
	template class IccTransform<Rgb<uint16_t>, Rgba<uint16_t>>;
	template class IccTransform<Rgb<uint16_t>, CieXYZa>;

	// RGBA
	template class IccTransform<Rgba<float>, Rgb<float>>;
	template class IccTransform<Rgba<float>, Rgb<uint8_t>>;
	template class IccTransform<Rgba<float>, Rgb<uint16_t>>;
	template class IccTransform<Rgba<float>, Bgr<float>>;
	template class IccTransform<Rgba<float>, Bgr<uint8_t>>;
	template class IccTransform<Rgba<float>, Bgr<uint16_t>>;
	template class IccTransform<Rgba<float>, CieXYZ>;
	template class IccTransform<Rgba<float>, Rgba<float>>;
	template class IccTransform<Rgba<float>, Rgba<uint8_t>>;
	template class IccTransform<Rgba<float>, Rgba<uint16_t>>;
	template class IccTransform<Rgba<float>, CieXYZa>;
	template class IccTransform<Rgba<uint8_t>, Rgb<float>>;
	template class IccTransform<Rgba<uint8_t>, Rgb<uint8_t>>;
	template class IccTransform<Rgba<uint8_t>, Rgb<uint16_t>>;
	template class IccTransform<Rgba<uint8_t>, Bgr<float>>;
	template class IccTransform<Rgba<uint8_t>, Bgr<uint8_t>>;
	template class IccTransform<Rgba<uint8_t>, Bgr<uint16_t>>;
	template class IccTransform<Rgba<uint8_t>, CieXYZ>;
	template class IccTransform<Rgba<uint8_t>, Rgba<float>>;
	template class IccTransform<Rgba<uint8_t>, Rgba<uint8_t>>;
	template class IccTransform<Rgba<uint8_t>, Rgba<uint16_t>>;
	template class IccTransform<Rgba<uint8_t>, CieXYZa>;
	template class IccTransform<Rgba<uint16_t>, Rgb<float>>;
	template class IccTransform<Rgba<uint16_t>, Rgb<uint8_t>>;
	template class IccTransform<Rgba<uint16_t>, Rgb<uint16_t>>;
	template class IccTransform<Rgba<uint16_t>, Bgr<float>>;
	template class IccTransform<Rgba<uint16_t>, Bgr<uint8_t>>;
	template class IccTransform<Rgba<uint16_t>, Bgr<uint16_t>>;
	template class IccTransform<Rgba<uint16_t>, CieXYZ>;
	template class IccTransform<Rgba<uint16_t>, Rgba<float>>;
	template class IccTransform<Rgba<uint16_t>, Rgba<uint8_t>>;
	template class IccTransform<Rgba<uint16_t>, Rgba<uint16_t>>;
	template class IccTransform<Rgba<uint16_t>, CieXYZa>;

	// BGR
	template class IccTransform<Bgr<float>, Rgb<float>>;
	template class IccTransform<Bgr<float>, Rgb<uint8_t>>;
	template class IccTransform<Bgr<float>, Rgb<uint16_t>>;
	template class IccTransform<Bgr<float>, Bgr<float>>;
	template class IccTransform<Bgr<float>, Bgr<uint8_t>>;
	template class IccTransform<Bgr<float>, Bgr<uint16_t>>;
	template class IccTransform<Bgr<float>, CieXYZ>;
	template class IccTransform<Bgr<float>, Rgba<float>>;
	template class IccTransform<Bgr<float>, Rgba<uint8_t>>;
	template class IccTransform<Bgr<float>, Rgba<uint16_t>>;
	template class IccTransform<Bgr<float>, CieXYZa>;
	template class IccTransform<Bgr<uint8_t>, Rgb<float>>;
	template class IccTransform<Bgr<uint8_t>, Rgb<uint8_t>>;
	template class IccTransform<Bgr<uint8_t>, Rgb<uint16_t>>;
	template class IccTransform<Bgr<uint8_t>, Bgr<float>>;
	template class IccTransform<Bgr<uint8_t>, Bgr<uint8_t>>;
	template class IccTransform<Bgr<uint8_t>, Bgr<uint16_t>>;
	template class IccTransform<Bgr<uint8_t>, CieXYZ>;
	template class IccTransform<Bgr<uint8_t>, Rgba<float>>;
	template class IccTransform<Bgr<uint8_t>, Rgba<uint8_t>>;
	template class IccTransform<Bgr<uint8_t>, Rgba<uint16_t>>;
	template class IccTransform<Bgr<uint8_t>, CieXYZa>;
	template class IccTransform<Bgr<uint16_t>, Rgb<float>>;
	template class IccTransform<Bgr<uint16_t>, Rgb<uint8_t>>;
	template class IccTransform<Bgr<uint16_t>, Rgb<uint16_t>>;
	template class IccTransform<Bgr<uint16_t>, Bgr<float>>;
	template class IccTransform<Bgr<uint16_t>, Bgr<uint8_t>>;
	template class IccTransform<Bgr<uint16_t>, Bgr<uint16_t>>;
	template class IccTransform<Bgr<uint16_t>, CieXYZ>;
	template class IccTransform<Bgr<uint16_t>, Rgba<float>>;
	template class IccTransform<Bgr<uint16_t>, Rgba<uint8_t>>;
	template class IccTransform<Bgr<uint16_t>, Rgba<uint16_t>>;
	template class IccTransform<Bgr<uint16_t>, CieXYZa>;

	// BGRA
	template class IccTransform<Bgra<float>, Rgb<float>>;
	template class IccTransform<Bgra<float>, Rgb<uint8_t>>;
	template class IccTransform<Bgra<float>, Rgb<uint16_t>>;
	template class IccTransform<Bgra<float>, Bgr<float>>;
	template class IccTransform<Bgra<float>, Bgr<uint8_t>>;
	template class IccTransform<Bgra<float>, Bgr<uint16_t>>;
	template class IccTransform<Bgra<float>, CieXYZ>;
	template class IccTransform<Bgra<float>, Rgba<float>>;
	template class IccTransform<Bgra<float>, Rgba<uint8_t>>;
	template class IccTransform<Bgra<float>, Rgba<uint16_t>>;
	template class IccTransform<Bgra<float>, Bgra<float>>;
	template class IccTransform<Bgra<float>, Bgra<uint8_t>>;
	template class IccTransform<Bgra<float>, Bgra<uint16_t>>;
	template class IccTransform<Bgra<float>, CieXYZa>;
	template class IccTransform<Bgra<uint8_t>, Rgb<float>>;
	template class IccTransform<Bgra<uint8_t>, Rgb<uint8_t>>;
	template class IccTransform<Bgra<uint8_t>, Rgb<uint16_t>>;
	template class IccTransform<Bgra<uint8_t>, Bgr<float>>;
	template class IccTransform<Bgra<uint8_t>, Bgr<uint8_t>>;
	template class IccTransform<Bgra<uint8_t>, Bgr<uint16_t>>;
	template class IccTransform<Bgra<uint8_t>, CieXYZ>;
	template class IccTransform<Bgra<uint8_t>, Rgba<float>>;
	template class IccTransform<Bgra<uint8_t>, Rgba<uint8_t>>;
	template class IccTransform<Bgra<uint8_t>, Rgba<uint16_t>>;
	template class IccTransform<Bgra<uint8_t>, Bgra<float>>;
	template class IccTransform<Bgra<uint8_t>, Bgra<uint8_t>>;
	template class IccTransform<Bgra<uint8_t>, Bgra<uint16_t>>;
	template class IccTransform<Bgra<uint8_t>, CieXYZa>;
	template class IccTransform<Bgra<uint16_t>, Rgb<float>>;
	template class IccTransform<Bgra<uint16_t>, Rgb<uint8_t>>;
	template class IccTransform<Bgra<uint16_t>, Rgb<uint16_t>>;
	template class IccTransform<Bgra<uint16_t>, Bgr<float>>;
	template class IccTransform<Bgra<uint16_t>, Bgr<uint8_t>>;
	template class IccTransform<Bgra<uint16_t>, Bgr<uint16_t>>;
	template class IccTransform<Bgra<uint16_t>, CieXYZ>;
	template class IccTransform<Bgra<uint16_t>, Rgba<float>>;
	template class IccTransform<Bgra<uint16_t>, Rgba<uint8_t>>;
	template class IccTransform<Bgra<uint16_t>, Rgba<uint16_t>>;
	template class IccTransform<Bgra<uint16_t>, Bgra<float>>;
	template class IccTransform<Bgra<uint16_t>, Bgra<uint8_t>>;
	template class IccTransform<Bgra<uint16_t>, Bgra<uint16_t>>;
	template class IccTransform<Bgra<uint16_t>, CieXYZa>;

	// XYZ
	template class IccTransform<CieXYZ, Rgb<float>>;
	template class IccTransform<CieXYZ, Rgb<uint8_t>>;
	template class IccTransform<CieXYZ, Rgb<uint16_t>>;
	template class IccTransform<CieXYZ, Bgr<float>>;
	template class IccTransform<CieXYZ, Bgr<uint8_t>>;
	template class IccTransform<CieXYZ, Bgr<uint16_t>>;
	template class IccTransform<CieXYZ, CieXYZ>;
	template class IccTransform<CieXYZ, Rgba<float>>;
	template class IccTransform<CieXYZ, Rgba<uint8_t>>;
	template class IccTransform<CieXYZ, Rgba<uint16_t>>;
	template class IccTransform<CieXYZ, CieXYZa>;

	// XYZA
	//template class IccTransform<CieXYZa, Rgb<float>>;
	//template class IccTransform<CieXYZa, Rgb<uint8_t>>;
	//template class IccTransform<CieXYZa, Rgb<uint16_t>>;
	//template class IccTransform<CieXYZa, Bgr<float>>;
	//template class IccTransform<CieXYZa, Bgr<uint8_t>>;
	//template class IccTransform<CieXYZa, Bgr<uint16_t>>;
	//template class IccTransform<CieXYZa, CieXYZ>;
	template class IccTransform<CieXYZa, Rgba<float>>;
	template class IccTransform<CieXYZa, Rgba<uint8_t>>;
	template class IccTransform<CieXYZa, Rgba<uint16_t>>;
	template class IccTransform<CieXYZa, CieXYZa>;
}
