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

#ifndef Kros_XrUi_Styling_Layout_SizeSpec_hpp
#define Kros_XrUi_Styling_Layout_SizeSpec_hpp

#include <optional>
#include "Kros/XrUi/Styling/Groups/FlowStyleSpec.hpp"
#include "SizeComputed.hpp"
#include "SizeLengthSpec.hpp"

namespace Kros::XrUi::Styling
{
	struct PhysicalSizeSpec
	{
		public:
			SizeLengthSpec X;
			SizeLengthSpec Y;
			SizeLengthSpec Z;

			constexpr PhysicalSizeSpec(SizeLengthSpecOption value);
			/* TODO: constexpr */ PhysicalSizeSpec(boost::qvm::vec<Geometry::Length, 3> value);
			/* TODO: constexpr */ PhysicalSizeSpec(SizeLengthSpec value);
			/* TODO: constexpr */ PhysicalSizeSpec(SizeLengthSpec x, SizeLengthSpec y);
			/* TODO: constexpr */ PhysicalSizeSpec(SizeLengthSpec x, SizeLengthSpec y, SizeLengthSpec z);

			/* TODO: constexpr */ explicit operator SizeComputed() const;

			constexpr bool operator ==(const PhysicalSizeSpec &rhs) const;
			constexpr bool operator !=(const PhysicalSizeSpec &rhs) const;

			constexpr bool GetIsFullySpecified() const;
			SizeComputed Compute(const SizeComputed *parent) const;
	};

	struct LogicalSizeSpec
	{
		public:
			SizeLengthSpec Primary;
			SizeLengthSpec Secondary;
			SizeLengthSpec Tertiary;

			/* TODO: constexpr */ LogicalSizeSpec(SizeLengthSpec primary, SizeLengthSpec secondary);
			/* TODO: constexpr */ LogicalSizeSpec(SizeLengthSpec primary, SizeLengthSpec secondary, SizeLengthSpec tertiary);

			constexpr bool operator ==(const LogicalSizeSpec &rhs) const;
			constexpr bool operator !=(const LogicalSizeSpec &rhs) const;

			constexpr bool GetIsFullySpecified(const FlowStyleSpec &flows) const;
			SizeComputed Compute(const SizeComputed *parent, const Flow &flow) const;
	};

	class SizeSpec;

	template <typename T>
	constexpr const T *get_if(const SizeSpec *obj);

	class SizeSpec
	{
		template <typename T>
		friend constexpr const T *Styling::get_if(const SizeSpec *obj);

		public:
			static const SizeLengthSpecOption Unspecified = SizeLengthSpecOption::Unspecified;
			static const SizeSpec Inherit;
			static const SizeSpec Auto;
			static const SizeSpec Zero;
			static const SizeSpec Infinity;

			constexpr SizeSpec();
			/* TODO: constexpr */ SizeSpec(SizeLengthSpec value);
			constexpr SizeSpec(SizeLengthSpecOption value);
			constexpr SizeSpec(SizeLengthContainerRatio value);
			constexpr SizeSpec(PhysicalSizeSpec value);
			/* TODO: constexpr */ SizeSpec(boost::qvm::vec<Geometry::Length, 3> value);
			/* TODO: constexpr */ SizeSpec(LogicalSizeSpec value);

			/* TODO: constexpr */ explicit operator SizeComputed() const;

			constexpr bool operator ==(const SizeSpec &rhs) const;
			constexpr bool operator !=(const SizeSpec &rhs) const;

			constexpr bool GetIsFullySpecified(const FlowStyleSpec &flows) const;
			SizeSpec GetCascaded(const SizeSpec &upper) const;
			void Cascade(const SizeSpec &upper);
			SizeComputed Compute(const SizeComputed *parent, const Flow &flow) const;
		private:
			std::variant
			<
				PhysicalSizeSpec,
				LogicalSizeSpec
			> mValue;
	};

	template <typename T>
	inline constexpr const T *get_if(const SizeSpec *obj)
	{
		return std::get_if<T>(&obj->mValue);
	}

	inline constexpr PhysicalSizeSpec::PhysicalSizeSpec(SizeLengthSpecOption value) :
		X(value), Y(value), Z(value)
	{
	}

	inline PhysicalSizeSpec::PhysicalSizeSpec(boost::qvm::vec<Geometry::Length, 3> value) :
		X(boost::qvm::X(value)), Y(boost::qvm::Y(value)), Z(boost::qvm::Z(value))
	{
	}

	inline PhysicalSizeSpec::PhysicalSizeSpec(SizeLengthSpec value) :
		PhysicalSizeSpec(value, value, value)
	{
	}

	inline PhysicalSizeSpec::PhysicalSizeSpec(SizeLengthSpec x, SizeLengthSpec y) :
		PhysicalSizeSpec(x, y, SizeLengthSpec::Unspecified)
	{
	}

	inline PhysicalSizeSpec::PhysicalSizeSpec(SizeLengthSpec x, SizeLengthSpec y, SizeLengthSpec z) :
		X(x),
		Y(y),
		Z(z)
	{
	}

	inline PhysicalSizeSpec::operator SizeComputed() const
	{
		return Compute(nullptr);
	}

	inline constexpr bool PhysicalSizeSpec::operator ==(const PhysicalSizeSpec &rhs) const
	{
		return
			(X == rhs.X) and
			(Y == rhs.Y) and
			(Z == rhs.Z);
	}

	inline constexpr bool PhysicalSizeSpec::operator !=(const PhysicalSizeSpec &rhs) const
	{
		return
			(X != rhs.X) or
			(Y != rhs.Y) or
			(Z != rhs.Z);
	}

	inline constexpr bool PhysicalSizeSpec::GetIsFullySpecified() const
	{
		return
			X.GetIsFullySpecified() and
			Y.GetIsFullySpecified() and
			Z.GetIsFullySpecified();
	}

	inline LogicalSizeSpec::LogicalSizeSpec(SizeLengthSpec primary, SizeLengthSpec secondary) :
		LogicalSizeSpec(primary, secondary, SizeLengthSpec::Unspecified)
	{
	}

	inline LogicalSizeSpec::LogicalSizeSpec(SizeLengthSpec primary, SizeLengthSpec secondary, SizeLengthSpec tertiary) :
		Primary(primary),
		Secondary(secondary),
		Tertiary(tertiary)
	{
	}

	inline constexpr bool LogicalSizeSpec::operator ==(const LogicalSizeSpec &rhs) const
	{
		return
			(Primary == rhs.Primary) and
			(Secondary == rhs.Secondary) and
			(Tertiary == rhs.Tertiary);
	}

	inline constexpr bool LogicalSizeSpec::operator !=(const LogicalSizeSpec &rhs) const
	{
		return
			(Primary != rhs.Primary) or
			(Secondary != rhs.Secondary) or
			(Tertiary != rhs.Tertiary);
	}

	inline constexpr bool LogicalSizeSpec::GetIsFullySpecified(const FlowStyleSpec &flows) const
	{
		return
			flows.GetIsFullySpecified() and
			Primary.GetIsFullySpecified() and
			Secondary.GetIsFullySpecified() and
			Tertiary.GetIsFullySpecified();
	}

	inline constexpr SizeSpec::SizeSpec() :
		SizeSpec(Unspecified)
	{
	}

	inline constexpr SizeSpec::SizeSpec(SizeLengthSpecOption value) :
		SizeSpec(PhysicalSizeSpec(value))
	{
	}

	inline constexpr SizeSpec::SizeSpec(SizeLengthContainerRatio value) :
		SizeSpec(PhysicalSizeSpec(value))
	{
	}

	inline SizeSpec::SizeSpec(SizeLengthSpec value) :
		SizeSpec(PhysicalSizeSpec(value))
	{
	}

	inline constexpr SizeSpec::SizeSpec(PhysicalSizeSpec value) :
		mValue(value)
	{
	}

	inline SizeSpec::SizeSpec(boost::qvm::vec<Geometry::Length, 3> value) :
		SizeSpec(PhysicalSizeSpec(value))
	{
	}

	inline SizeSpec::SizeSpec(LogicalSizeSpec value) :
		mValue(value)
	{
		if (value.Primary == value.Secondary)
			mValue = PhysicalSizeSpec(value.Primary, value.Secondary, value.Tertiary);
	}

	inline SizeSpec::operator SizeComputed() const
	{
		return SizeComputed(std::get<PhysicalSizeSpec>(mValue));
	}

	inline constexpr bool SizeSpec::operator ==(const SizeSpec &rhs) const
	{
		return mValue == rhs.mValue;
	}

	inline constexpr bool SizeSpec::operator !=(const SizeSpec &rhs) const
	{
		return mValue != rhs.mValue;
	}

	inline constexpr bool SizeSpec::GetIsFullySpecified(const FlowStyleSpec &flows) const
	{
		if (const auto *physical = std::get_if<PhysicalSizeSpec>(&mValue))
			return physical->GetIsFullySpecified();
		else if (const auto *logical = std::get_if<LogicalSizeSpec>(&mValue))
			return logical->GetIsFullySpecified(flows);
		else
			return false;
	}
}

#endif
