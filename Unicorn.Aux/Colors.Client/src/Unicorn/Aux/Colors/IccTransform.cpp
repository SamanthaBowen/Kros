#include "IccTransform.hpp"

#include <lcms2.h>
#include "IccProfile.hpp"

using namespace std;
using namespace Unicorn::Aux::Colors;

namespace
{
	template <typename T>
	extern uint32_t LcmsFormat;

	#define DEFINE_FORMAT(unicornType, lcmsFormat) \
		template <> \
		constexpr uint32_t LcmsFormat< unicornType > = \
		lcmsFormat

	DEFINE_FORMAT(Rgb<float>, TYPE_RGB_FLT);
	DEFINE_FORMAT(Rgb<uint8_t>, TYPE_RGB_8);
	DEFINE_FORMAT(Rgba<float>, TYPE_RGBA_FLT);
	DEFINE_FORMAT(Rgba<uint8_t>, TYPE_RGBA_8);
	DEFINE_FORMAT(CieXYZ, TYPE_XYZ_FLT);

	constexpr uint32_t LcmsIntent(IccRenderingIntent renderingIntent)
	{
		switch (renderingIntent)
		{
			case IccRenderingIntent::AbsoluteColorimetric:
				return INTENT_ABSOLUTE_COLORIMETRIC;
			case IccRenderingIntent::Perceptual:
				return INTENT_PERCEPTUAL;
			case IccRenderingIntent::RelativeColorimetric:
				return INTENT_RELATIVE_COLORIMETRIC;
			case IccRenderingIntent::Saturation:
				return INTENT_SATURATION;
		}
	}
}

template <typename Src, typename Dst>
IccTransform<Src, Dst>::IccTransform
(
	const IccProfile &src, const IccProfile &dst,
	IccRenderingIntent renderingIntent
)
{
	mLcmsHandle =
		cmsCreateTransform
		(
			src.mLcmsHandle, LcmsFormat<Src>,
			dst.mLcmsHandle, LcmsFormat<Dst>,
			LcmsIntent(renderingIntent),
			0
		);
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
	cmsDoTransform(mLcmsHandle, &src, &dst, size);
}

namespace Unicorn
{
namespace Aux
{
namespace Colors
{
	template class IccTransform<Rgb<float>, Rgb<float>>;
	template class IccTransform<Rgb<float>, CieXYZ>;
	template class IccTransform<Rgb<uint8_t>, Rgb<uint8_t>>;
	template class IccTransform<Rgb<uint8_t>, CieXYZ>;
	template class IccTransform<Rgba<float>, Rgba<float>>;
	template class IccTransform<Rgba<uint8_t>, Rgba<uint8_t>>;
	template class IccTransform<CieXYZ, Rgb<float>>;
	template class IccTransform<CieXYZ, Rgb<uint8_t>>;
}
}
}
