#ifndef Unicorn_Aux_Colors_IccProfile_hpp
#define Unicorn_Aux_Colors_IccProfile_hpp

#include <functional>
#include <fstream>
#include <memory>
#include <type_traits>

#include <Unicorn/Utils/Text/utf.hpp>

#include "Color.hpp"
#include "Rgb.hpp"
#include "IccConverter.hpp"
#include "IccTransform.hpp"
#include "RenderingIntent.hpp"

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

		private:
			template <typename T>
			using ConvertedColor =
				std::conditional_t
				<
					std::is_assignable_v<Rgba<float>, T>,
					Colora,
					std::conditional_t
					<
						std::is_assignable_v<Rgb<float>, T>,
						Color,
						void
					>
				>;

			template <typename T>
				using ConvertedXYZ =
					std::conditional_t
					<
						std::is_assignable_v<Rgba<float>, T>,
						CieXYZa,
						std::conditional_t
						<
							std::is_assignable_v<Rgb<float>, T>,
							CieXYZ,
							void
						>
					>;
		public:
			IccProfile(const Utils::Text::utf8 &filepath);
			~IccProfile();

			template <typename Dst>
			IccConverter<ConvertedColor<Dst>, Dst> GetConverterFromColor(RenderingIntent renderingIntent) const;

			template <typename Src>
			IccConverter<Src, ConvertedColor<Src>> GetConverterToColor(RenderingIntent renderingIntent) const;
		private:
			static IccProfile sProfileXYZ;

			void *mLcmsHandle;

			explicit IccProfile(void *lcmsHandle);
	};

	template <typename Dst>
	IccConverter<IccProfile::ConvertedColor<Dst>, Dst> IccProfile::GetConverterFromColor(RenderingIntent renderingIntent) const
	{
		return
			IccConverter<ConvertedColor<Dst>, Dst>
			(
				IccTransform<ConvertedXYZ<Dst>, Dst>
				(
					sProfileXYZ, *this,
					renderingIntent
				)
			);
	}

	template <typename Src>
	IccConverter<Src, IccProfile::ConvertedColor<Src>> IccProfile::GetConverterToColor(RenderingIntent renderingIntent) const
	{
		return
			IccConverter<Src, ConvertedColor<Src>>
			(
				IccTransform<Src, ConvertedXYZ<Src>>
				(
					*this, sProfileXYZ,
					renderingIntent
				)
			);
	}
}
}
}

#endif
