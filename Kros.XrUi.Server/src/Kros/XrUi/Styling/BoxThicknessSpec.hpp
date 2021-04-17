#ifndef Kros_XrUi_Styling_BoxThicknessSpec_hpp
#define Kros_XrUi_Styling_BoxThicknessSpec_hpp

#include <variant>

#include "Kros/XrUi/Geometry/BoxThickness.hpp"

#include "LogicalBoxThickness.hpp"
#include "Flow.hpp"

#include "Groups/FlowStyleSpec.hpp"

namespace Kros::XrUi::Styling
{
	enum class BoxThicknessSpecOption
	{
		Unspecified,
		Inherit,		//!< Inherit effective value from parent.
	};
	
	//! \brief Represents a specification of a BoxThickness.
	class BoxThicknessSpec
	{
		public:
			static constexpr BoxThicknessSpecOption Unspecified =	BoxThicknessSpecOption::Unspecified;
			static constexpr BoxThicknessSpecOption Inherit =		BoxThicknessSpecOption::Inherit;
			
			constexpr BoxThicknessSpec();
			constexpr BoxThicknessSpec(BoxThicknessSpecOption other);
			constexpr BoxThicknessSpec(Geometry::Length other);
			constexpr BoxThicknessSpec(const Geometry::BoxThickness& other);
			constexpr BoxThicknessSpec(const LogicalBoxThickness& other);

			explicit operator Geometry::BoxThickness() const;
			
			bool operator ==(const BoxThicknessSpec &rhs) const;
			bool operator !=(const BoxThicknessSpec &rhs) const;

			bool GetIsFullySpecified() const;
			bool GetIsFullySpecified(const FlowStyleSpec &flows) const;
			
			BoxThicknessSpec Cascade(const BoxThicknessSpec &upper) const;
			Geometry::BoxThickness Compute(const Flow &flow, std::optional<std::reference_wrapper<const Geometry::BoxThickness>> parent) const;
		private:
			std::variant
			<
				BoxThicknessSpecOption,
				Geometry::BoxThickness,
				LogicalBoxThickness
			> mValue;
	};

	inline constexpr BoxThicknessSpec::BoxThicknessSpec() :
		BoxThicknessSpec(BoxThicknessSpecOption::Unspecified)
	{
	}
	
	inline constexpr BoxThicknessSpec::BoxThicknessSpec(BoxThicknessSpecOption other) :
		mValue(other)
	{
	}

	inline constexpr BoxThicknessSpec::BoxThicknessSpec(Geometry::Length other) :
		mValue
		(
			std::in_place_type<Geometry::BoxThickness>,
			other, other, other, other, other, other
		)
	{
	}
	
	inline constexpr BoxThicknessSpec::BoxThicknessSpec(const Geometry::BoxThickness& other) :
		mValue(other)
	{
	}
	
	inline constexpr BoxThicknessSpec::BoxThicknessSpec(const LogicalBoxThickness& other) :
		mValue(other)
	{
	}
	
	inline BoxThicknessSpec::operator Geometry::BoxThickness() const
	{
		return std::get<Geometry::BoxThickness>(mValue);
	}
	
	inline bool BoxThicknessSpec::operator ==(const BoxThicknessSpec &rhs) const
	{
		return mValue == rhs.mValue;
	}
	
	inline bool BoxThicknessSpec::operator !=(const BoxThicknessSpec &rhs) const
	{
		return mValue != rhs.mValue;
	}
	
	inline bool BoxThicknessSpec::GetIsFullySpecified() const
	{
		return std::holds_alternative<Geometry::BoxThickness>(mValue);
	}
	
	inline bool BoxThicknessSpec::GetIsFullySpecified(const FlowStyleSpec &flows) const
	{
		if (std::holds_alternative<Geometry::BoxThickness>(mValue))
			return true;
		else if (std::holds_alternative<LogicalBoxThickness>(mValue))
			return flows.GetIsFullySpecified();
		else
			return false;
	}
	
	inline BoxThicknessSpec BoxThicknessSpec::Cascade(const BoxThicknessSpec &upper) const
	{
		if (*this == Unspecified)
			return upper;
		else
			return *this;
	}
	
	inline Geometry::BoxThickness BoxThicknessSpec::Compute
	(
		const Flow &flow, std::optional<std::reference_wrapper<const Geometry::BoxThickness>> parent
	) const
	{
		if (const auto option = std::get_if<BoxThicknessSpecOption>(&mValue))
		{
			switch (*option)
			{
				case BoxThicknessSpecOption::Unspecified:
				case BoxThicknessSpecOption::Inherit:
					return parent.value();
			}
		}
		else if (const auto physical = std::get_if<Geometry::BoxThickness>(&mValue))
			return *physical;
		else if (const auto logical = std::get_if<LogicalBoxThickness>(&mValue))
			return logical->Compute(flow);
		else
			throw std::bad_variant_access();
	}
}

#endif
