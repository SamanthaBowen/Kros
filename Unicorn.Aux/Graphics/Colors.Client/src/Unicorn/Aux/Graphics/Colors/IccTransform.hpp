#ifndef Unicorn_Aux_Graphics_Colors_IccTransform_hpp
#define Unicorn_Aux_Graphics_Colors_IccTransform_hpp

#include "CiexyY.hpp"
#include "CieXYZ.hpp"
#include "Cmyk.hpp"
#include "Hsl.hpp"
#include "Hsv.hpp"
#include "Rgb.hpp"
#include "Color.hpp"
#include "RenderingIntent.hpp"

namespace Unicorn
{
namespace Aux
{
namespace Graphics
{
namespace Colors
{
	class IccProfile;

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
	extern template class IccTransform<Rgb<float>, CieXYZ>;
	extern template class IccTransform<Rgb<float>, Rgba<float>>;
	extern template class IccTransform<Rgb<float>, Rgba<uint8_t>>;
	extern template class IccTransform<Rgb<float>, Rgba<uint16_t>>;
	extern template class IccTransform<Rgb<float>, CieXYZa>;

	// RGB<uint8>
	extern template class IccTransform<Rgb<uint8_t>, Rgb<float>>;
	extern template class IccTransform<Rgb<uint8_t>, Rgb<uint8_t>>;
	extern template class IccTransform<Rgb<uint8_t>, Rgb<uint16_t>>;
	extern template class IccTransform<Rgb<uint8_t>, CieXYZ>;
	extern template class IccTransform<Rgb<uint8_t>, Rgba<float>>;
	extern template class IccTransform<Rgb<uint8_t>, Rgba<uint8_t>>;
	extern template class IccTransform<Rgb<uint8_t>, Rgba<uint16_t>>;
	extern template class IccTransform<Rgb<uint8_t>, CieXYZa>;

	// RGB<uint16>
	extern template class IccTransform<Rgb<uint16_t>, Rgb<float>>;
	extern template class IccTransform<Rgb<uint16_t>, Rgb<uint8_t>>;
	extern template class IccTransform<Rgb<uint16_t>, Rgb<uint16_t>>;
	extern template class IccTransform<Rgb<uint16_t>, CieXYZ>;
	extern template class IccTransform<Rgb<uint16_t>, Rgba<float>>;
	extern template class IccTransform<Rgb<uint16_t>, Rgba<uint8_t>>;
	extern template class IccTransform<Rgb<uint16_t>, Rgba<uint16_t>>;
	extern template class IccTransform<Rgb<uint16_t>, CieXYZa>;

	// RGBA<float>
	extern template class IccTransform<Rgba<float>, Rgb<float>>;
	extern template class IccTransform<Rgba<float>, Rgb<uint8_t>>;
	extern template class IccTransform<Rgba<float>, Rgb<uint16_t>>;
	extern template class IccTransform<Rgba<float>, CieXYZ>;
	extern template class IccTransform<Rgba<float>, Rgba<float>>;
	extern template class IccTransform<Rgba<float>, Rgba<uint8_t>>;
	extern template class IccTransform<Rgba<float>, Rgba<uint16_t>>;
	extern template class IccTransform<Rgba<float>, CieXYZa>;

	// RGBA<uint8>
	extern template class IccTransform<Rgba<uint8_t>, Rgb<float>>;
	extern template class IccTransform<Rgba<uint8_t>, Rgb<uint8_t>>;
	extern template class IccTransform<Rgba<uint8_t>, Rgb<uint16_t>>;
	extern template class IccTransform<Rgba<uint8_t>, CieXYZ>;
	extern template class IccTransform<Rgba<uint8_t>, Rgba<float>>;
	extern template class IccTransform<Rgba<uint8_t>, Rgba<uint8_t>>;
	extern template class IccTransform<Rgba<uint8_t>, Rgba<uint16_t>>;
	extern template class IccTransform<Rgba<uint8_t>, CieXYZa>;

	// RGBA<uint16>
	extern template class IccTransform<Rgba<uint16_t>, Rgb<float>>;
	extern template class IccTransform<Rgba<uint16_t>, Rgb<uint8_t>>;
	extern template class IccTransform<Rgba<uint16_t>, Rgb<uint16_t>>;
	extern template class IccTransform<Rgba<uint16_t>, CieXYZ>;
	extern template class IccTransform<Rgba<uint16_t>, Rgba<float>>;
	extern template class IccTransform<Rgba<uint16_t>, Rgba<uint8_t>>;
	extern template class IccTransform<Rgba<uint16_t>, Rgba<uint16_t>>;
	extern template class IccTransform<Rgba<uint16_t>, CieXYZa>;

	// XYZ
	extern template class IccTransform<CieXYZ, Rgb<float>>;
	extern template class IccTransform<CieXYZ, Rgb<uint8_t>>;
	extern template class IccTransform<CieXYZ, Rgb<uint16_t>>;
	extern template class IccTransform<CieXYZ, CieXYZ>;
	extern template class IccTransform<CieXYZ, Rgba<float>>;
	extern template class IccTransform<CieXYZ, Rgba<uint8_t>>;
	extern template class IccTransform<CieXYZ, Rgba<uint16_t>>;
	extern template class IccTransform<CieXYZ, CieXYZa>;

	// XYZA
	extern template class IccTransform<CieXYZa, Rgb<float>>;
	extern template class IccTransform<CieXYZa, Rgb<uint8_t>>;
	extern template class IccTransform<CieXYZa, Rgb<uint16_t>>;
	extern template class IccTransform<CieXYZa, CieXYZ>;
	extern template class IccTransform<CieXYZa, Rgba<float>>;
	extern template class IccTransform<CieXYZa, Rgba<uint8_t>>;
	extern template class IccTransform<CieXYZa, Rgba<uint16_t>>;
	extern template class IccTransform<CieXYZa, CieXYZa>;
}
}
}
}

#endif
