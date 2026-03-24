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

#ifndef Kros_XrUi_Styling_Layout_SizeComputed_hpp
#define Kros_XrUi_Styling_Layout_SizeComputed_hpp

#include <variant>
#include <boost/qvm/vec_access.hpp>
#include <Kros/Utils/Geometry/BoostExtension/qvm_units.hpp>
#include <Kros/Utils/Hash/hash.hpp>
#include "Kros/XrUi/Geometry/Quantities.hpp"
#include "SizeLengthComputed.hpp"
#include "SizeSemiresolved.hpp"

namespace Kros::XrUi::Styling
{
	struct SizeComputed
	{
		public:
			static const SizeLengthComputedOption Auto = SizeLengthComputedOption::Auto;
			static constexpr const Geometry::Length Zero = Geometry::Length::from_value(0);
			static constexpr const Geometry::Length Infinity = Geometry::Length::from_value(std::numeric_limits<double>::infinity());

			SizeLengthComputed X;
			SizeLengthComputed Y;
			SizeLengthComputed Z;

			/* TODO: constexpr */ SizeComputed(const SizeComputed &other) = default;
			/* TODO: constexpr */ SizeComputed(SizeLengthComputed value);
			/* TODO: constexpr */ SizeComputed(SizeLengthComputed x, SizeLengthComputed y, SizeLengthComputed z);

			operator boost::qvm::vec<SizeLengthComputed, 3>() const;

			constexpr bool operator ==(const SizeComputed &rhs) const;
			constexpr bool operator !=(const SizeComputed &rhs) const;

			/* TODO: constexpr */ size_t hash_code() const;

			SizeSemiresolved Semiresolve(boost::qvm::vec<Geometry::Length, 3> automaticSize) const;

			boost::qvm::vec<Geometry::Length, 3> Resolve
			(
				boost::qvm::vec<Geometry::Length, 3> automaticSize,
				boost::qvm::vec<Geometry::Length, 3> containerSize,
				boost::qvm::vec<double, 3> containerTotalRatio
			) const;

			boost::qvm::vec<Geometry::Length, 3> Resolve(boost::qvm::vec<Geometry::Length, 3> automaticSize) const;
	};

	inline const SizeLengthComputed &X(const SizeComputed &obj) { return obj.X; }
	inline SizeLengthComputed &X(SizeComputed &obj) { return obj.X; }
	inline SizeLengthComputed &&X(SizeComputed &&obj) { return std::move(obj.X); }

	inline const SizeLengthComputed &Y(const SizeComputed &obj) { return obj.Y; }
	inline SizeLengthComputed &Y(SizeComputed &obj) { return obj.Y; }
	inline SizeLengthComputed &&Y(SizeComputed &&obj) { return std::move(obj.Y); }

	inline const SizeLengthComputed &Z(const SizeComputed &obj) { return obj.Z; }
	inline SizeLengthComputed &Z(SizeComputed &obj) { return obj.Z; }
	inline SizeLengthComputed &&Z(SizeComputed &&obj) { return std::move(obj.Z); }

	inline SizeComputed::SizeComputed(SizeLengthComputed value) :
		SizeComputed(value, value, value)
	{
	}

	inline SizeComputed::SizeComputed(SizeLengthComputed x, SizeLengthComputed y, SizeLengthComputed z) :
		X(x),
		Y(y),
		Z(z)
	{
	}

	inline SizeComputed::operator boost::qvm::vec<SizeLengthComputed, 3>() const
	{
		return { X, Y, Z };
	}

	inline constexpr bool SizeComputed::operator ==(const SizeComputed &rhs) const
	{
		return
			(X == rhs.X) and
			(Y == rhs.Y) and
			(Z == rhs.Z);
	}

	inline constexpr bool SizeComputed::operator !=(const SizeComputed &rhs) const
	{
		return
			(X != rhs.X) or
			(Y != rhs.Y) or
			(Z != rhs.Z);
	}

	inline size_t SizeComputed::hash_code() const
	{
		return Utils::combined_hash(X, Y, Z);
	}
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Styling::SizeComputed>
	{
		inline constexpr size_t operator ()(const Kros::XrUi::Styling::SizeComputed &obj)
		{
			return obj.hash_code();
		}
	};
}

#endif
