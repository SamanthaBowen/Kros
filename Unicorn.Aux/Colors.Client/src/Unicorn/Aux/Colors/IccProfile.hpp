#ifndef Unicorn_Aux_Colors_IccProfile_hpp
#define Unicorn_Aux_Colors_IccProfile_hpp

#include <functional>
#include <fstream>
#include <memory>

#include <Unicorn/Utils/Text/utf.hpp>

#include "Color.hpp"
#include "IccConverter.hpp"
#include "IccTransform.hpp"
#include "IccRenderingIntent.hpp"

namespace Unicorn
{
namespace Aux
{
namespace Colors
{
	template <typename Src, typename Dst>
	class IccTransform;

	class IccProfile
	{
		template <typename Src, typename Dst>
		friend class Colors::IccTransform;

		public:
			IccProfile(const Utils::Text::utf8 &filepath);
			~IccProfile();

			template <typename Dst>
			IccConverter<Color, Dst> GetConverterFromColor() const;

			template <typename Src>
			IccConverter<Src, Color> GetConverterToColor() const;
		private:
			static IccProfile sProfileXYZ;

			void *mLcmsHandle;

			explicit IccProfile(void *lcmsHandle);
	};

	template <typename Dst>
	IccConverter<Color, Dst> IccProfile::GetConverterFromColor() const
	{
		return
			IccConverter<Color, Dst>
			(
				IccTransform<CieXYZ, Dst>
				(
					sProfileXYZ, *this,
					IccRenderingIntent::RelativeColorimetric
				)
			);
	}

	template <typename Src>
	IccConverter<Src, Color> IccProfile::GetConverterToColor() const
	{
		return
			IccConverter<Src, Color>
			(
				IccTransform<Src, CieXYZ>
				(
					*this, sProfileXYZ,
					IccRenderingIntent::RelativeColorimetric
				)
			);
	}
}
}
}

#endif
