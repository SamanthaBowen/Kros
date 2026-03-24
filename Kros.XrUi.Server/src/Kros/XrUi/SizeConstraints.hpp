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

#ifndef Kros_XrUi_SizeConstraints_hpp
#define Kros_XrUi_SizeConstraints_hpp

#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_operations.hpp>
#include <Kros/Utils/Geometry/BoostExtension/qvm_units.hpp>

#include "Geometry/Quantities.hpp"

namespace Kros::XrUi
{
	/*!
		\brief Represents minimum, preferred, and maximum sizes of a Widget.
	*/
	struct SizeConstraints
	{
		public:
			SizeConstraints() :
				SizeConstraints
				(
					boost::qvm::zero_vec<Geometry::Length, 3>(),
					boost::qvm::zero_vec<Geometry::Length, 3>(),
					boost::qvm::zero_vec<Geometry::Length, 3>()
				)
			{
			}

			explicit SizeConstraints
			(
				const boost::qvm::vec<Geometry::Length, 3> &minimum,
				const boost::qvm::vec<Geometry::Length, 3> &preferred,
				const boost::qvm::vec<Geometry::Length, 3> &maximum
			) :
				Minimum(minimum),
				Preferred(preferred),
				Maximum(maximum)
			{
			}

			boost::qvm::vec<Geometry::Length, 3> Minimum;
			boost::qvm::vec<Geometry::Length, 3> Preferred;
			boost::qvm::vec<Geometry::Length, 3> Maximum;
			
			bool operator==(const SizeConstraints &rhs) const;
			bool operator!=(const SizeConstraints &rhs) const;
			SizeConstraints operator+(const boost::qvm::vec<Geometry::Length, 3> &rhs) const;
			SizeConstraints operator-(const boost::qvm::vec<Geometry::Length, 3> &rhs) const;
			
			SizeConstraints &operator+=(const boost::qvm::vec<Geometry::Length, 3> &rhs);
			SizeConstraints &operator-=(const boost::qvm::vec<Geometry::Length, 3> &rhs);
	};

	inline bool SizeConstraints::operator==(const SizeConstraints &rhs) const
	{
		return
			(Minimum == rhs.Minimum) and
			(Preferred == rhs.Preferred) and
			(Maximum == rhs.Maximum);
	}

	inline bool SizeConstraints::operator!=(const SizeConstraints &rhs) const
	{
		return
			(Minimum != rhs.Minimum) or
			(Preferred != rhs.Preferred) or
			(Maximum != rhs.Maximum);
	}

	inline SizeConstraints SizeConstraints::operator+(const boost::qvm::vec<Geometry::Length, 3> &rhs) const
	{
		return
			SizeConstraints
			(
				Minimum + rhs,
				Preferred + rhs,
				Maximum + rhs
			);
	}

	inline SizeConstraints SizeConstraints::operator-(const boost::qvm::vec<Geometry::Length, 3> &rhs) const
	{
		return
			SizeConstraints
			(
				Minimum - rhs,
				Preferred - rhs,
				Maximum - rhs
			);
	}
	
	inline SizeConstraints &SizeConstraints::operator+=(const boost::qvm::vec<Geometry::Length, 3> &rhs)
	{
		Minimum += rhs;
		Preferred += rhs;
		Maximum += rhs;
		
		return *this;
	}
	
	inline SizeConstraints &SizeConstraints::operator-=(const boost::qvm::vec<Geometry::Length, 3> &rhs)
	{
		Minimum -= rhs;
		Preferred -= rhs;
		Maximum -= rhs;
		
		return *this;
	}
}

#endif
