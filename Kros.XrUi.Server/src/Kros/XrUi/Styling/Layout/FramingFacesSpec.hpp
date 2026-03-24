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

#ifndef Kros_XrUi_Styling_Layout_FramingFacesSpec_hpp
#define Kros_XrUi_Styling_Layout_FramingFacesSpec_hpp

#include <Kros/Utils/Geometry/BoxFaces3d.hpp>

#include "../Flow.hpp"
#include "../LengthSpec.hpp"
#include "../LogicalBoxFaces3d.hpp"
#include "Framing.hpp"
#include "FramingVisibilitySpec.hpp"

namespace Kros::XrUi::Styling
{
	struct FramingFacesThicknessSpec
	{
		public:
			static constexpr const LengthSpecOption Unspecified = LengthSpecOption::Unspecified;
			static constexpr const LengthSpecOption Inherit = LengthSpecOption::Inherit;

			constexpr FramingFacesThicknessSpec();
			constexpr FramingFacesThicknessSpec(LengthSpecOption value);
			constexpr FramingFacesThicknessSpec(const Utils::BoxFaces3d<LengthSpec> &value);
			constexpr FramingFacesThicknessSpec(const LogicalBoxFaces3d<LengthSpec> &value);

			constexpr operator Utils::BoxFaces3d<Geometry::Length>() const;

			constexpr bool operator ==(const FramingFacesThicknessSpec &rhs) const;
			constexpr bool operator !=(const FramingFacesThicknessSpec &rhs) const;

			constexpr bool GetIsFullySpecified() const;
			FramingFacesThicknessSpec GetCascaded(const FramingFacesThicknessSpec &upper) const;
			void Cascade(const FramingFacesThicknessSpec &upper);
			Utils::BoxFaces3d<Geometry::Length> Compute(const Utils::BoxFaces3d<Geometry::Length> &parent, Flow flow) const;
			Utils::BoxFaces3d<Geometry::Length> Compute(std::nullopt_t parent, Flow flow) const;
		private:
			std::variant<Utils::BoxFaces3d<LengthSpec>, LogicalBoxFaces3d<LengthSpec>> mValue;
	};

	struct FramingFacesVisibilitySpec
	{
		public:
			static constexpr const FramingVisibilitySpecOption Unspecified = FramingVisibilitySpecOption::Unspecified;
			static constexpr const FramingVisibilitySpecOption Inherit = FramingVisibilitySpecOption::Inherit;
			static const FramingFacesVisibilitySpec BackOnly;

			constexpr FramingFacesVisibilitySpec();
			constexpr FramingFacesVisibilitySpec(FramingVisibilitySpec value);
			constexpr FramingFacesVisibilitySpec(const Utils::BoxFaces3d<FramingVisibilitySpec> &value);
			constexpr FramingFacesVisibilitySpec(const LogicalBoxFaces3d<FramingVisibilitySpec> &value);

			constexpr operator Utils::BoxFaces3d<bool>() const;

			constexpr bool operator ==(const FramingFacesVisibilitySpec &rhs) const;
			constexpr bool operator !=(const FramingFacesVisibilitySpec &rhs) const;

			constexpr bool GetIsFullySpecified() const;
			FramingFacesVisibilitySpec GetCascaded(const FramingFacesVisibilitySpec &upper) const;
			void Cascade(const FramingFacesVisibilitySpec &upper);
			Utils::BoxFaces3d<bool> Compute(const Utils::BoxFaces3d<bool> &parent, Flow flow) const;
			Utils::BoxFaces3d<bool> Compute(std::nullopt_t parent, Flow flow) const;
		private:
			std::variant<Utils::BoxFaces3d<FramingVisibilitySpec>, LogicalBoxFaces3d<FramingVisibilitySpec>> mValue;
	};

	class FramingFacesSpec
	{
		public:
			static const FramingFacesSpec Unspecified;
			static const FramingFacesSpec Inherit;
			static constexpr const FramingFaces None = FramingFaces::None;

			FramingFacesThicknessSpec Thickness;
			FramingFacesVisibilitySpec Visibility;

			constexpr FramingFacesSpec();
			constexpr FramingFacesSpec(const FramingFaces &other);
			FramingFacesSpec(const FramingFacesThicknessSpec &thickness);
			FramingFacesSpec(const FramingFacesVisibilitySpec &visibility);
			FramingFacesSpec(FramingVisibilitySpec visibility);
			FramingFacesSpec(const FramingFacesThicknessSpec &thickness, const FramingFacesVisibilitySpec &visibility);
			FramingFacesSpec(const FramingFacesThicknessSpec &thickness, FramingVisibilitySpec visibility);

			constexpr explicit operator FramingFaces() const;

			constexpr bool operator ==(const FramingFacesSpec &rhs) const;
			constexpr bool operator !=(const FramingFacesSpec &rhs) const;

			constexpr bool GetIsFullySpecified() const;
			FramingFacesSpec GetCascaded(const FramingFacesSpec &upper) const;
			void Cascade(const FramingFacesSpec &upper);
			FramingFaces Compute(const FramingFaces *parent, Flow flow) const;
	};

	inline constexpr FramingFacesThicknessSpec::FramingFacesThicknessSpec()
	{
	}

	inline constexpr FramingFacesThicknessSpec::FramingFacesThicknessSpec(LengthSpecOption value) :
		mValue
		(
			std::in_place_type<Utils::BoxFaces3d<LengthSpec>>,
			value, value, value, value, value, value
		)
	{
	}

	inline constexpr FramingFacesThicknessSpec::FramingFacesThicknessSpec(const Utils::BoxFaces3d<LengthSpec> &value) :
		mValue(value)
	{

	}

	inline constexpr FramingFacesThicknessSpec::FramingFacesThicknessSpec(const LogicalBoxFaces3d<LengthSpec> &value) :
		mValue(value)
	{
	}

	inline constexpr FramingFacesThicknessSpec::operator Utils::BoxFaces3d<Geometry::Length>() const
	{
		const auto &physical = std::get<Utils::BoxFaces3d<LengthSpec>>(mValue);

		return
			{
				Geometry::Length(physical.Left), Geometry::Length(physical.Right),
				Geometry::Length(physical.Bottom), Geometry::Length(physical.Top),
				Geometry::Length(physical.Back), Geometry::Length(physical.Front),
			};
	}

	inline constexpr bool FramingFacesThicknessSpec::operator ==(const FramingFacesThicknessSpec &rhs) const
	{
		return mValue == rhs.mValue;
	}

	inline constexpr bool FramingFacesThicknessSpec::operator !=(const FramingFacesThicknessSpec &rhs) const
	{
		return mValue != rhs.mValue;
	}

	inline constexpr bool FramingFacesThicknessSpec::GetIsFullySpecified() const
	{
		if (const auto *physical = std::get_if<Utils::BoxFaces3d<LengthSpec>>(&mValue))
		{
			return
				physical->Left.GetIsFullySpecified() and
				physical->Right.GetIsFullySpecified() and
				physical->Bottom.GetIsFullySpecified() and
				physical->Top.GetIsFullySpecified() and
				physical->Back.GetIsFullySpecified() and
				physical->Front.GetIsFullySpecified();
		}
		else
			return false;
	}

	inline constexpr FramingFacesVisibilitySpec::FramingFacesVisibilitySpec()
	{
	}

	inline constexpr FramingFacesVisibilitySpec::FramingFacesVisibilitySpec(FramingVisibilitySpec value) :
		mValue
		(
			std::in_place_type<Utils::BoxFaces3d<FramingVisibilitySpec>>,
			value, value,
			value, value,
			value, value
		)
	{
	}

	inline constexpr FramingFacesVisibilitySpec::FramingFacesVisibilitySpec(const Utils::BoxFaces3d<FramingVisibilitySpec> &value) :
		mValue(value)
	{

	}

	inline constexpr FramingFacesVisibilitySpec::FramingFacesVisibilitySpec(const LogicalBoxFaces3d<FramingVisibilitySpec> &value) :
		mValue(value)
	{
	}

	inline constexpr const FramingFacesVisibilitySpec FramingFacesVisibilitySpec::BackOnly =
		Utils::BoxFaces3d<FramingVisibilitySpec>
		{
			false, false, false, false, true, false
		};

	inline constexpr FramingFacesVisibilitySpec::operator Utils::BoxFaces3d<bool>() const
	{
		const auto &physical = std::get<Utils::BoxFaces3d<FramingVisibilitySpec>>(mValue);

		return
			{
				bool(physical.Left), bool(physical.Right),
				bool(physical.Bottom), bool(physical.Top),
				bool(physical.Back), bool(physical.Front),
			};
	}

	inline constexpr bool FramingFacesVisibilitySpec::operator ==(const FramingFacesVisibilitySpec &rhs) const
	{
		return mValue == rhs.mValue;
	}

	inline constexpr bool FramingFacesVisibilitySpec::operator !=(const FramingFacesVisibilitySpec &rhs) const
	{
		return mValue != rhs.mValue;
	}

	inline constexpr bool FramingFacesVisibilitySpec::GetIsFullySpecified() const
	{
		if (const auto *physical = std::get_if<Utils::BoxFaces3d<FramingVisibilitySpec>>(&mValue))
		{
			return
				physical->Left.GetIsFullySpecified() and
				physical->Right.GetIsFullySpecified() and
				physical->Bottom.GetIsFullySpecified() and
				physical->Top.GetIsFullySpecified() and
				physical->Back.GetIsFullySpecified() and
				physical->Front.GetIsFullySpecified();
		}
		else
			return false;
	}

	inline constexpr FramingFacesSpec::FramingFacesSpec()
	{
	}

	inline constexpr FramingFacesSpec::FramingFacesSpec(const FramingFaces &other) :
		Thickness(other.GetThickness()),
		Visibility(other.GetVisibility())
	{
	}

	inline FramingFacesSpec::FramingFacesSpec(const FramingFacesThicknessSpec &thickness) :
		Thickness(thickness)
	{
	}
	
	inline FramingFacesSpec::FramingFacesSpec(const FramingFacesVisibilitySpec &visibility) :
		Visibility(visibility)
	{
	}

	inline FramingFacesSpec::FramingFacesSpec(FramingVisibilitySpec visibility) :
		Visibility(visibility)
	{
	}

	inline FramingFacesSpec::FramingFacesSpec(const FramingFacesThicknessSpec &thickness, const FramingFacesVisibilitySpec &visibility) :
		Thickness(thickness),
		Visibility(visibility)
	{
	}

	inline FramingFacesSpec::FramingFacesSpec(const FramingFacesThicknessSpec &thickness, FramingVisibilitySpec visibility) :
		Thickness(thickness),
		Visibility(visibility)
	{
	}

	inline const FramingFacesSpec FramingFacesSpec::Unspecified {};
	inline const FramingFacesSpec FramingFacesSpec::Inherit { FramingFacesThicknessSpec::Inherit, FramingFacesVisibilitySpec::Inherit };

	inline constexpr FramingFacesSpec::operator FramingFaces() const
	{
		return
			FramingFaces
			(
				Utils::BoxFaces3d<Geometry::Length>(Thickness),
				Utils::BoxFaces3d<bool>(Visibility)
			);
	}

	inline constexpr bool FramingFacesSpec::operator ==(const FramingFacesSpec &rhs) const
	{
		return
			(Thickness == rhs.Thickness) and
			(Visibility == rhs.Visibility);
	}

	inline constexpr bool FramingFacesSpec::operator !=(const FramingFacesSpec &rhs) const
	{
		return !(*this == rhs);
	}

	inline constexpr bool FramingFacesSpec::GetIsFullySpecified() const
	{
		return
			Thickness.GetIsFullySpecified() and
			Visibility.GetIsFullySpecified();
	}
}

#endif
