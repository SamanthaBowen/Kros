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

#ifndef Kros_Aux_Graphics_Colors_IccProfile_hpp
#define Kros_Aux_Graphics_Colors_IccProfile_hpp

#include <filesystem>
#include <functional>
#include <memory>
#include <type_traits>

#include <Kros/Utils/array_view.hpp>
#include <Kros/Utils/Text/utf.hpp>

#include "Color.hpp"
#include "Rgb.hpp"
#include "IccConverter.hpp"
#include "IccTransform.hpp"
#include "RenderingIntent.hpp"

namespace Kros::Aux::Graphics::Colors
{
	template <typename Src, typename Dst>
	class IccTransform;

	//! \brief Color space as a ICC (International Color Consortium) Profile.
	class IccProfile
	{
		template <typename Src, typename Dst>
		friend class Colors::IccTransform;

		private:
			template <typename T>
			using ConvertedColor =
				std::enable_if_t
				<
					std::is_assignable_v<Rgba<float>, T> ||
					std::is_assignable_v<Rgb<float>, T>,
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
					>
				>;

			template <typename T>
				using ConvertedXYZ =
					std::enable_if_t
					<
						std::is_same_v<T, Colora> ||
						std::is_same_v<T, Color>,
						std::conditional_t
						<
							std::is_same_v<T, Colora>,
							CieXYZa,
							std::conditional_t
							<
								std::is_same_v<T, Color>,
								CieXYZ,
								void
							>
						>
					>;
		public:
			static std::shared_ptr<const IccProfile> GetSrgbProfile();

			IccProfile(const Utils::array_view<std::byte> &data);
			IccProfile(std::vector<std::byte> data);
			IccProfile(const std::filesystem::path &filepath);
			~IccProfile();

			Utils::array_view<std::byte> GetData() const;
			Utils::Text::utf8 GetEnglishName() const;

			template <typename Dst>
			IccConverter<ConvertedColor<Dst>, Dst> GetConverterFromColor(RenderingIntent renderingIntent = RenderingIntent::RelativeColorimetric) const;

			template <typename Src, typename Dst = ConvertedColor<Src>>
			IccConverter<Src, Dst> GetConverterToColor(RenderingIntent renderingIntent = RenderingIntent::RelativeColorimetric) const;
		private:
			static IccProfile sProfileXYZ;

			std::vector<std::byte> mData;
			void *mLcmsHandle;

			explicit IccProfile(void *lcmsHandle);
	};

	inline Utils::array_view<std::byte> IccProfile::GetData() const
	{
		return Utils::array_view<std::byte>(mData.data(), mData.size());
	}

	template <typename Dst>
	IccConverter<IccProfile::ConvertedColor<Dst>, Dst> IccProfile::GetConverterFromColor(RenderingIntent renderingIntent) const
	{
		return
			IccConverter<ConvertedColor<Dst>, Dst>
			(
				IccTransform<ConvertedXYZ<ConvertedColor<Dst>>, Dst>
				(
					sProfileXYZ, *this,
					renderingIntent
				)
			);
	}

	template <typename Src, typename Dst>
	IccConverter<Src, Dst> IccProfile::GetConverterToColor(RenderingIntent renderingIntent) const
	{
		return
			IccConverter<Src, Dst>
			(
				IccTransform<Src, ConvertedXYZ<Dst>>
				(
					*this, sProfileXYZ,
					renderingIntent
				)
			);
	}
}

#endif
