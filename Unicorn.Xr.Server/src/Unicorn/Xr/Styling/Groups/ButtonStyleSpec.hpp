#ifndef Unicorn_Xr_Styling_Groups_ButtonStyleSpec_hpp
#define Unicorn_Xr_Styling_Groups_ButtonStyleSpec_hpp

#include <optional>

#include "ButtonStyle.hpp"
#include "ColorStyleSpec.hpp"
#include "../LengthSpec.hpp"
#include "../MaterialSpec.hpp"

namespace Unicorn::Xr::Styling
{
	class SlotPaddingSpec
	{
		public:
			static const SlotPaddingSpec Unspecified;

			constexpr SlotPaddingSpec();
			SlotPaddingSpec(boost::qvm::vec<Geometry::Length, 2> value);
			SlotPaddingSpec(Geometry::Length x, Geometry::Length y);

			constexpr bool operator ==(const SlotPaddingSpec &rhs) const;
			constexpr bool operator !=(const SlotPaddingSpec &rhs) const;

			explicit operator boost::qvm::vec<Geometry::Length, 2>() const;

			constexpr bool GetIsDefault() const;
			constexpr bool GetIsFullySpecified() const;
			SlotPaddingSpec Cascade(const SlotPaddingSpec &upper) const;
			boost::qvm::vec<Geometry::Length, 2> Compute(std::optional<boost::qvm::vec<Geometry::Length, 2>> parent) const;
		private:
			std::optional<boost::qvm::vec<Geometry::Length, 2>> mValue;
	};

	inline constexpr SlotPaddingSpec::SlotPaddingSpec()
	{
	}

	inline constexpr const SlotPaddingSpec SlotPaddingSpec::Unspecified = SlotPaddingSpec();

	inline SlotPaddingSpec::SlotPaddingSpec(boost::qvm::vec<Geometry::Length, 2> value) :
		mValue(value)
	{
	}

	inline SlotPaddingSpec::SlotPaddingSpec(Geometry::Length x, Geometry::Length y) :
		mValue({ x, y })
	{
	}

	inline constexpr bool SlotPaddingSpec::operator ==(const SlotPaddingSpec &rhs) const
	{
		if (mValue and rhs.mValue)
		{
			return
				(X(*mValue) == X(*rhs.mValue)) and
				(Y(*mValue) == Y(*rhs.mValue));
		}
		else
			return !mValue and !rhs.mValue;
	}

	inline constexpr bool SlotPaddingSpec::operator !=(const SlotPaddingSpec &rhs) const
	{
		return !(*this == rhs);
	}

	inline SlotPaddingSpec::operator boost::qvm::vec<Geometry::Length, 2>() const
	{
		return mValue.value();
	}

	inline constexpr bool SlotPaddingSpec::GetIsDefault() const
	{
		return mValue == std::nullopt;
	}

	inline constexpr bool SlotPaddingSpec::GetIsFullySpecified() const
	{
		return mValue.has_value();
	}

	inline SlotPaddingSpec SlotPaddingSpec::Cascade(const SlotPaddingSpec &upper) const
	{
		if (*this == Unspecified)
			return upper;
		else
			return *this;
	}

	inline boost::qvm::vec<Geometry::Length, 2> SlotPaddingSpec::Compute(std::optional<boost::qvm::vec<Geometry::Length, 2>> parent) const
	{
		if (mValue)
			return *mValue;
		else
			return parent.value();
	}

	struct ButtonStyleSpec
	{
		LengthSpec SlotDepth;
		SlotPaddingSpec SlotPadding;
		MaterialSpec SlotMaterial;

		explicit operator ButtonStyle() const;

		/* TODO: 
		bool operator ==(const ButtonStyleSpec &rhs) const;
		bool operator !=(const ButtonStyleSpec &rhs) const;
		*/

		bool GetIsDefault() const;
		bool GetIsFullySpecified() const;
		bool GetIsFullySpecified(const ColorStyleSpec &colors, const ModelStyleSpec &model) const;
		ButtonStyleSpec Cascade(const ButtonStyleSpec &upper) const;
		ButtonStyle Compute(const ColorStyle &colors, std::optional<std::reference_wrapper<const ButtonStyle>> parent) const;
	};

	inline ButtonStyleSpec::operator ButtonStyle() const
	{
		return
			ButtonStyle
			{
				Geometry::Length(SlotDepth),
				boost::qvm::vec<Geometry::Length, 2>(SlotPadding),
				(const class Material &)(SlotMaterial)
			};
	}

	/* TODO: 
	inline bool ButtonStyleSpec::operator ==(const ButtonStyleSpec &rhs) const
	{
		return
			(SlotDepth == rhs.SlotDepth) and
			(SlotPadding == rhs.SlotPadding) and
			(SlotMaterial == rhs.SlotMaterial);
	}

	inline bool ButtonStyleSpec::operator !=(const ButtonStyleSpec &rhs) const
	{
		return
			(SlotDepth != rhs.SlotDepth) or
			(SlotPadding != rhs.SlotPadding) or
			(SlotMaterial != rhs.SlotMaterial);
	}
	*/

	inline bool ButtonStyleSpec::GetIsDefault() const
	{
		return
			(SlotDepth == LengthSpec::Unspecified) and
			(SlotPadding == SlotPaddingSpec::Unspecified) and
			(SlotMaterial == MaterialSpec::Unspecified);
	}

	inline bool ButtonStyleSpec::GetIsFullySpecified() const
	{
		return
			SlotDepth.GetIsFullySpecified() and
			SlotPadding.GetIsFullySpecified() and
			SlotMaterial.GetIsFullySpecified();
	}

	inline bool ButtonStyleSpec::GetIsFullySpecified(const ColorStyleSpec &colors, const ModelStyleSpec &model) const
	{
		return
			SlotDepth.GetIsFullySpecified() and
			SlotPadding.GetIsFullySpecified() and
			SlotMaterial.GetIsFullySpecified(colors, model);
	}

	inline ButtonStyleSpec ButtonStyleSpec::Cascade(const ButtonStyleSpec &upper) const
	{
		return
			ButtonStyleSpec
			{
				SlotDepth.Cascade(upper.SlotDepth),
				SlotPadding.Cascade(upper.SlotPadding),
				SlotMaterial.Cascade(upper.SlotMaterial)
			};
	}

	inline ButtonStyle ButtonStyleSpec::Compute(const ColorStyle &colors, std::optional<std::reference_wrapper<const ButtonStyle>> parent) const
	{
		return
			ButtonStyle
			{
				SlotDepth.Compute(parent ? Geometry::Length(parent->get().SlotDepth) : std::optional<Geometry::Length>(std::nullopt)),
				SlotPadding.Compute(parent ? boost::qvm::vec<Geometry::Length, 2>(parent->get().SlotPadding) : std::optional<boost::qvm::vec<Geometry::Length, 2>>(std::nullopt)),
				SlotMaterial.Compute
				(
					colors,
					std::nullopt,
					parent ? (const class Material &)(parent->get().SlotMaterial) : std::optional<std::reference_wrapper<const class Material>>(std::nullopt)
				)
			};
	}
}

#endif
