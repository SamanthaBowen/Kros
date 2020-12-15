#ifndef Unicorn_Xr_Styling_Groups_TextStyle_hpp
#define Unicorn_Xr_Styling_Groups_TextStyle_hpp

#include <variant>
#include <Unicorn/Utils/Hash/hash.hpp>

#include "Unicorn/Xr/Geometry/Quantities.hpp"

namespace Unicorn::Xr::Styling
{
	struct TextStyle
	{
		Geometry::Length FontSize;

		constexpr TextStyle();
		constexpr explicit TextStyle(Geometry::Length fontSize);

		bool operator ==(const TextStyle &rhs) const;
		bool operator !=(const TextStyle &rhs) const;

		size_t hash_code() const;
	};

	inline constexpr TextStyle::TextStyle() :
		FontSize(Geometry::Length::from_value(0.015625)) // Just an arbitrary value that should fit nicely within a float.
	{
	}

	inline constexpr TextStyle::TextStyle(Geometry::Length fontSize) :
		FontSize(fontSize)
	{
	}

	inline bool TextStyle::operator ==(const TextStyle &rhs) const
	{
		return
			FontSize == rhs.FontSize;
	}

	inline bool TextStyle::operator !=(const TextStyle &rhs) const
	{
		return
			FontSize != rhs.FontSize;
	}

	inline size_t TextStyle::hash_code() const
	{
		return Utils::combined_hash(FontSize.value());
	}

	enum class FontSizeSpecOption
	{
		Unspecified,
		Inherit,
	};

	struct FontSizeSpec
	{
		public:
			static constexpr const FontSizeSpecOption Unspecified = FontSizeSpecOption::Unspecified;
			static constexpr const FontSizeSpecOption Inherit = FontSizeSpecOption::Inherit;

			constexpr FontSizeSpec();
			constexpr FontSizeSpec(const FontSizeSpec &other);
			constexpr FontSizeSpec(FontSizeSpecOption value);
			constexpr FontSizeSpec(Geometry::Length value);

			constexpr explicit operator Geometry::Length() const;

			constexpr bool operator ==(const FontSizeSpec &rhs) const;
			constexpr bool operator !=(const FontSizeSpec &rhs) const;

			constexpr bool GetIsFullySpecified() const;
			constexpr FontSizeSpec Cascade(const FontSizeSpec &upper) const;
			Geometry::Length Compute(std::optional<std::reference_wrapper<const Geometry::Length>> parent) const;
		private:
			std::variant
			<
				FontSizeSpecOption,
				Geometry::Length
			>
			mValue;
	};

	inline constexpr FontSizeSpec::FontSizeSpec(const FontSizeSpec &other) :
		FontSizeSpec()
	{
		mValue = other.mValue;
	}

	inline constexpr FontSizeSpec::FontSizeSpec(FontSizeSpecOption value) :
		mValue(value)
	{
	}

	inline constexpr FontSizeSpec::FontSizeSpec(Geometry::Length value) :
		mValue(value)
	{
	}

	inline constexpr FontSizeSpec::FontSizeSpec() :
		FontSizeSpec(Unspecified)
	{
	}

	inline constexpr FontSizeSpec::operator Geometry::Length() const
	{
		return std::get<Geometry::Length>(mValue);
	}

	inline constexpr bool FontSizeSpec::operator ==(const FontSizeSpec &rhs) const
	{
		return mValue == rhs.mValue;
	}

	inline constexpr bool FontSizeSpec::operator !=(const FontSizeSpec &rhs) const
	{
		return mValue != rhs.mValue;
	}

	inline constexpr bool FontSizeSpec::GetIsFullySpecified() const
	{
		return std::holds_alternative<Geometry::Length>(mValue);
	}

	inline constexpr FontSizeSpec FontSizeSpec::Cascade(const FontSizeSpec &upper) const
	{
		if (*this == Unspecified)
			return upper;
		else
			return *this;
	}

	inline Geometry::Length FontSizeSpec::Compute(std::optional<std::reference_wrapper<const Geometry::Length>> parent) const
	{
		if (const auto option = std::get_if<FontSizeSpecOption>(&mValue))
		{
			switch (*option)
			{
				case Unspecified:
					return parent.value();
				case Inherit:
					return parent.value();
			}
		}
		else if (const auto fontSize = std::get_if<Geometry::Length>(&mValue))
			return *fontSize;
		else
			throw std::bad_variant_access();
	}

	struct TextStyleSpec
	{
		FontSizeSpec FontSize;
		
		constexpr TextStyleSpec() = default;
		constexpr TextStyleSpec(TextStyle other);
		constexpr explicit TextStyleSpec(FontSizeSpec fontSize);
		
		constexpr explicit operator TextStyle() const;
		
		/* TODO: 
		constexpr bool operator ==(const TextStyleSpec &rhs) const;
		constexpr bool operator !=(const TextStyleSpec &rhs) const;
		*/
		
		constexpr bool GetIsDefault() const;
		constexpr bool GetIsFullySpecified() const;
		constexpr TextStyleSpec Cascade(const TextStyleSpec &upper) const;
		TextStyle Compute(std::optional<std::reference_wrapper<const TextStyle>> parent) const;
	};

	inline constexpr TextStyleSpec::TextStyleSpec(TextStyle other) :
		FontSize(other.FontSize)
	{
	}

	inline constexpr TextStyleSpec::TextStyleSpec(FontSizeSpec fontSize) :
		FontSize(fontSize)
	{
	}

	inline constexpr TextStyleSpec::operator TextStyle() const
	{
		return
			TextStyle
			{
				Geometry::Length(FontSize)
			};
	}

	/* TODO: 
	inline constexpr bool TextStyleSpec::operator ==(const TextStyleSpec &rhs) const
	{
		return
			(FontSize == rhs.FontSize);
	}

	inline constexpr bool TextStyleSpec::operator !=(const TextStyleSpec &rhs) const
	{
		return
			(FontSize != rhs.FontSize);
	}
	*/

	inline constexpr bool TextStyleSpec::GetIsDefault() const
	{
		return
			(FontSize == FontSizeSpec::Unspecified);
	}

	inline constexpr bool TextStyleSpec::GetIsFullySpecified() const
	{
		return
			(FontSize.GetIsFullySpecified());
	}

	inline constexpr TextStyleSpec TextStyleSpec::Cascade(const TextStyleSpec &upper) const
	{
		return
			TextStyleSpec
			{
				FontSize.Cascade(upper.FontSize)
			};
	}

	inline TextStyle TextStyleSpec::Compute(std::optional<std::reference_wrapper<const TextStyle>> parent) const
	{
		return
			TextStyle
			{
				FontSize.Compute(parent ? parent->get().FontSize : std::optional<Geometry::Length>(std::nullopt))
			};
	}
}

namespace std
{
	template <>
	struct hash<Unicorn::Xr::Styling::TextStyle>
	{
		inline size_t operator ()(const Unicorn::Xr::Styling::TextStyle &obj)
		{
			return obj.hash_code();
		}
	};
}

#endif
