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

#ifndef Kros_XrUi_Styling_ColoraSpec_hpp
#define Kros_XrUi_Styling_ColoraSpec_hpp

#include <variant>
#include <Kros/Aux/Graphics/Colors/Color.hpp>

namespace Kros::XrUi::Styling
{
	class ColorStyle;

	enum class ColoraSpecOption
	{
		Unspecified,
	};

	enum class ColoraSpecReference
	{
		Inherit,	//!< Inherit effective value from parent.
		Foreground,	//!< Use Color from ColorStyle.
		Background,	//!< Use BackgroundColor from ColorStyle.
		Accent,		//!< Use AccentColor from ColorStyle.
		Text,		//!< Use TextColor from ColorStyle.
	};

	//! \brief Pairs a ColoraSpecReference with a RGB (red, green, blue) color multiplier and an alpha (opacity) multiplier.
	class ColoraSpecReferenceComputation
	{
		public:
			static constexpr ColoraSpecReference Inherit =		ColoraSpecReference::Inherit;
			static constexpr ColoraSpecReference Foreground =	ColoraSpecReference::Foreground;
			static constexpr ColoraSpecReference Background =	ColoraSpecReference::Background;
			static constexpr ColoraSpecReference Accent =		ColoraSpecReference::Accent;
			static constexpr ColoraSpecReference Text =			ColoraSpecReference::Text;

			constexpr ColoraSpecReferenceComputation(ColoraSpecReference reference);
			explicit constexpr ColoraSpecReferenceComputation(ColoraSpecReference reference, double multiplier);
			explicit constexpr ColoraSpecReferenceComputation(ColoraSpecReference reference, double colorMultiplier, double alphaMultiplier);

			explicit constexpr ColoraSpecReferenceComputation(ColoraSpecReferenceComputation base, double multiplier);
			explicit constexpr ColoraSpecReferenceComputation(ColoraSpecReferenceComputation base, double colorMultiplier, double alphaMultiplier);

			constexpr bool operator ==(const ColoraSpecReferenceComputation &rhs) const;
			constexpr bool operator !=(const ColoraSpecReferenceComputation &rhs) const;

			constexpr ColoraSpecReferenceComputation Blend(Aux::Graphics::Colors::Colora over) const;

			Aux::Graphics::Colors::Colora Compute
			(
				std::optional<std::reference_wrapper<const ColorStyle>> colorStyle,
				std::optional<std::reference_wrapper<const Aux::Graphics::Colors::Colora>> parent
			) const;
		private:
			ColoraSpecReference mReference;
			double mColorMultiplier;
			double mAlphaMultiplier;
			Aux::Graphics::Colors::Colora mBlendOver;
	};
	
	/*!
		\brief Represents a specification of a color with alpha channel.

		The computed value type is \ref Aux::Graphics::Colors::Colora "Colora".
	*/
	class ColoraSpec
	{
		public:
			static constexpr ColoraSpecOption Unspecified =		ColoraSpecOption::Unspecified;
			static constexpr ColoraSpecReference Inherit =		ColoraSpecReference::Inherit;
			static constexpr ColoraSpecReference Foreground =	ColoraSpecReference::Foreground;
			static constexpr ColoraSpecReference Background =	ColoraSpecReference::Background;
			static constexpr ColoraSpecReference Accent =		ColoraSpecReference::Accent;
			static constexpr ColoraSpecReference Text =			ColoraSpecReference::Text;
			
			constexpr ColoraSpec();
			constexpr ColoraSpec(ColoraSpecOption other);
			constexpr ColoraSpec(ColoraSpecReference other);
			constexpr ColoraSpec(ColoraSpecReferenceComputation other);
			constexpr ColoraSpec(Aux::Graphics::Colors::Colora other);
			constexpr ColoraSpec(Aux::Graphics::Colors::Color other);

			constexpr explicit operator Aux::Graphics::Colors::Colora() const;
			
			constexpr bool operator ==(const ColoraSpec &rhs) const;
			constexpr bool operator !=(const ColoraSpec &rhs) const;

			constexpr bool GetIsFullySpecified() const;
			ColoraSpec GetCascaded(const ColoraSpec &upper) const;
			void Cascade(const ColoraSpec &upper);
			
			Aux::Graphics::Colors::Colora Compute
			(
				std::optional<std::reference_wrapper<const ColorStyle>> colorStyle,
				std::optional<std::reference_wrapper<const Aux::Graphics::Colors::Colora>> parent
			) const;
		private:
			std::variant
			<
				ColoraSpecOption,
				ColoraSpecReferenceComputation,
				Aux::Graphics::Colors::Colora
			> mValue;
	};
	
	inline constexpr ColoraSpecReferenceComputation::ColoraSpecReferenceComputation(ColoraSpecReference reference) :
		ColoraSpecReferenceComputation(reference, 1.0)
	{
	}
	
	inline constexpr ColoraSpecReferenceComputation::ColoraSpecReferenceComputation(ColoraSpecReference reference, double multiplier) :
		ColoraSpecReferenceComputation(reference, multiplier, multiplier)
	{
	}
	
	inline constexpr ColoraSpecReferenceComputation::ColoraSpecReferenceComputation(ColoraSpecReference reference, double colorMultiplier, double alphaMultiplier) :
		mReference(reference),
		mColorMultiplier(colorMultiplier),
		mAlphaMultiplier(alphaMultiplier),
		mBlendOver(0.0, 0.0, 0.0, 0.0)
	{
	}
	
	inline constexpr ColoraSpecReferenceComputation::ColoraSpecReferenceComputation(ColoraSpecReferenceComputation base, double multiplier) :
		ColoraSpecReferenceComputation(base, multiplier, multiplier)
	{
	}
	
	inline constexpr ColoraSpecReferenceComputation::ColoraSpecReferenceComputation(ColoraSpecReferenceComputation base, double colorMultiplier, double alphaMultiplier) :
		ColoraSpecReferenceComputation
		(
			base.mReference,
			base.mColorMultiplier * colorMultiplier,
			base.mAlphaMultiplier * alphaMultiplier
		)
	{
	}
	
	inline constexpr bool ColoraSpecReferenceComputation::operator ==(const ColoraSpecReferenceComputation &rhs) const
	{
		return
			(mReference == rhs.mReference) and
			(mColorMultiplier == rhs.mColorMultiplier) and
			(mAlphaMultiplier == rhs.mAlphaMultiplier);
	}
	
	inline constexpr bool ColoraSpecReferenceComputation::operator !=(const ColoraSpecReferenceComputation &rhs) const
	{
		return
			(mReference != rhs.mReference) or
			(mColorMultiplier != rhs.mColorMultiplier) or
			(mAlphaMultiplier != rhs.mAlphaMultiplier);
	}
	
	inline constexpr ColoraSpecReferenceComputation ColoraSpecReferenceComputation::Blend(Aux::Graphics::Colors::Colora over) const
	{
		ColoraSpecReferenceComputation result = *this;
		
		result.mBlendOver = result.mBlendOver.Blend(over);
		return result;
	}
	
	inline constexpr ColoraSpec::ColoraSpec() :
		ColoraSpec(ColoraSpecOption::Unspecified)
	{
	}
	
	inline constexpr ColoraSpec::ColoraSpec(ColoraSpecOption other) :
		mValue(other)
	{
	}
	
	inline constexpr ColoraSpec::ColoraSpec(ColoraSpecReference other) :
		ColoraSpec(ColoraSpecReferenceComputation(other))
	{
	}
	
	inline constexpr ColoraSpec::ColoraSpec(ColoraSpecReferenceComputation other) :
		mValue(other)
	{
	}
	
	inline constexpr ColoraSpec::ColoraSpec(Aux::Graphics::Colors::Colora other) :
		mValue(other)
	{
	}
	
	inline constexpr ColoraSpec::ColoraSpec(Aux::Graphics::Colors::Color other) :
		mValue(Aux::Graphics::Colors::Colora(other))
	{
	}
	
	inline constexpr ColoraSpec::operator Aux::Graphics::Colors::Colora() const
	{
		return std::get<Aux::Graphics::Colors::Colora>(mValue);
	}
	
	inline constexpr bool ColoraSpec::operator ==(const ColoraSpec &rhs) const
	{
		return mValue == rhs.mValue;
	}
	
	inline constexpr bool ColoraSpec::operator !=(const ColoraSpec &rhs) const
	{
		return mValue != rhs.mValue;
	}
	
	inline constexpr bool ColoraSpec::GetIsFullySpecified() const
	{
		return std::holds_alternative<Aux::Graphics::Colors::Colora>(mValue);
	}
	
	inline ColoraSpec ColoraSpec::GetCascaded(const ColoraSpec &upper) const
	{
		if (*this == Unspecified)
			return upper;
		else
			return *this;
	}

	inline void ColoraSpec::Cascade(const ColoraSpec &upper)
	{
		if (*this == Unspecified)
			*this = upper;
	}
	
	inline Aux::Graphics::Colors::Colora ColoraSpec::Compute
	(
		std::optional<std::reference_wrapper<const ColorStyle>> colorStyle,
		std::optional<std::reference_wrapper<const Aux::Graphics::Colors::Colora>> parent
	) const
	{
		if (const auto option = std::get_if<ColoraSpecOption>(&mValue))
		{
			switch (*option)
			{
				case ColoraSpecOption::Unspecified:
					return parent.value();
			}
		}
		else if (const auto referenceComputation = std::get_if<ColoraSpecReferenceComputation>(&mValue))
			return referenceComputation->Compute(colorStyle, parent);
		else if (const auto colora = std::get_if<Aux::Graphics::Colors::Colora>(&mValue))
			return *colora;
		else
			throw std::bad_variant_access();
	}
}

#endif
