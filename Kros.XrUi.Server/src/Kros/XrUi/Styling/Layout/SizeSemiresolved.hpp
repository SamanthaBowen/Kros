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

#ifndef Kros_XrUi_Styling_Layout_SizeSemiresolved_hpp
#define Kros_XrUi_Styling_Layout_SizeSemiresolved_hpp

#include <variant>
#include <Kros/Utils/Geometry/Vec.hpp>
#include <Kros/Utils/Hash/hash.hpp>
#include "Kros/XrUi/Geometry/Quantities.hpp"
#include "SizeLengthSemiresolved.hpp"

namespace Kros::XrUi::Styling
{
	struct SizeSemiresolved
	{
		public:
			static const SizeSemiresolved Zero;
			static const SizeSemiresolved Infinity;

			SizeLengthSemiresolved X;
			SizeLengthSemiresolved Y;
			SizeLengthSemiresolved Z;

			/* TODO: constexpr */ SizeSemiresolved(const SizeSemiresolved &other) = default;
			/* TODO: constexpr */ SizeSemiresolved(SizeLengthSemiresolved value);
			/* TODO: constexpr */ SizeSemiresolved(SizeLengthSemiresolved x, SizeLengthSemiresolved y, SizeLengthSemiresolved z);
			constexpr SizeSemiresolved(Geometry::Length x, Geometry::Length y, Geometry::Length z);

			operator Utils::Geometry::Vec3<SizeLengthSemiresolved>() const;

			constexpr bool operator ==(const SizeSemiresolved &rhs) const;
			constexpr bool operator !=(const SizeSemiresolved &rhs) const;

			/* TODO: constexpr */ size_t hash_code() const;

			boost::qvm::vec<Geometry::Length, 3> Resolve
			(
				boost::qvm::vec<Geometry::Length, 3> containerSize,
				boost::qvm::vec<double, 3> containerTotalRatio = { 1, 1, 1 }
			) const;

			boost::qvm::vec<Geometry::Length, 3> Resolve() const;
	};

	inline const SizeLengthSemiresolved& X(const SizeSemiresolved& obj) { return obj.X; }
	inline SizeLengthSemiresolved& X(SizeSemiresolved& obj) { return obj.X; }
	inline SizeLengthSemiresolved&& X(SizeSemiresolved&& obj) { return std::move(obj.X); }

	inline const SizeLengthSemiresolved& Y(const SizeSemiresolved& obj) { return obj.Y; }
	inline SizeLengthSemiresolved& Y(SizeSemiresolved& obj) { return obj.Y; }
	inline SizeLengthSemiresolved&& Y(SizeSemiresolved&& obj) { return std::move(obj.Y); }

	inline const SizeLengthSemiresolved& Z(const SizeSemiresolved& obj) { return obj.Z; }
	inline SizeLengthSemiresolved& Z(SizeSemiresolved& obj) { return obj.Z; }
	inline SizeLengthSemiresolved&& Z(SizeSemiresolved&& obj) { return std::move(obj.Z); }

	inline SizeSemiresolved::SizeSemiresolved(SizeLengthSemiresolved value) :
		SizeSemiresolved(value, value, value)
	{
	}

	inline SizeSemiresolved::SizeSemiresolved(SizeLengthSemiresolved x, SizeLengthSemiresolved y, SizeLengthSemiresolved z) :
		X(x), Y(y), Z(z)
	{
	}

	inline constexpr SizeSemiresolved::SizeSemiresolved(Geometry::Length x, Geometry::Length y, Geometry::Length z) :
		X(x), Y(y), Z(z)
	{
	}

	inline constexpr const SizeSemiresolved SizeSemiresolved::Zero
	{
		Geometry::Length::from_value(0),
		Geometry::Length::from_value(0),
		Geometry::Length::from_value(0)
	};

	inline constexpr const SizeSemiresolved SizeSemiresolved::Infinity
	{
		Geometry::Length::from_value(std::numeric_limits<double>::infinity()),
		Geometry::Length::from_value(std::numeric_limits<double>::infinity()),
		Geometry::Length::from_value(std::numeric_limits<double>::infinity())
	};

	inline SizeSemiresolved::operator Utils::Geometry::Vec3<SizeLengthSemiresolved>() const
	{
		return { X, Y, Z };
	}

	inline constexpr bool SizeSemiresolved::operator ==(const SizeSemiresolved &rhs) const
	{
		return
			(X == rhs.X) and
			(Y == rhs.Y) and
			(Z == rhs.Z);
	}

	inline constexpr bool SizeSemiresolved::operator !=(const SizeSemiresolved &rhs) const
	{
		return
			(X != rhs.X) or
			(Y != rhs.Y) or
			(Z != rhs.Z);
	}

	inline size_t SizeSemiresolved::hash_code() const
	{
		return Utils::combined_hash(X, Y, Z);
	}

	inline boost::qvm::vec<Geometry::Length, 3> SizeSemiresolved::Resolve
	(
		boost::qvm::vec<Geometry::Length, 3> containerSize,
		boost::qvm::vec<double, 3> containerTotalRatio
	) const
	{
		return
			{
				X.Resolve(boost::qvm::X(containerSize), boost::qvm::X(containerTotalRatio)),
				Y.Resolve(boost::qvm::Y(containerSize), boost::qvm::Y(containerTotalRatio)),
				Z.Resolve(boost::qvm::Z(containerSize), boost::qvm::Z(containerTotalRatio))
			};
	}

	inline boost::qvm::vec<Geometry::Length, 3> SizeSemiresolved::Resolve() const
	{
		return { X.Resolve(), Y.Resolve(), Z.Resolve() };
	}
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Styling::SizeSemiresolved>
	{
		inline constexpr size_t operator ()(const Kros::XrUi::Styling::SizeSemiresolved &obj)
		{
			return obj.hash_code();
		}
	};
}

#endif
