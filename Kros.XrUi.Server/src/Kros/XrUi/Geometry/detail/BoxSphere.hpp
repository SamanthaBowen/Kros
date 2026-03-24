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

#ifndef Kros_XrUi_Geometry_detail_BoxSphere_hpp
#define Kros_XrUi_Geometry_detail_BoxSphere_hpp

#include "../Box.hpp"
#include "../Sphere.hpp"

namespace Kros::XrUi::Geometry::detail
{
	template <int I>
	inline bool BoxSphereContainmentCheck(const boost::qvm::vec<Length, 3> &boxHalfSize, const Sphere &sphere)
	{
		const auto sphCenter = boost::qvm::A<I>(sphere.Center);

		return
			(-boost::qvm::A<I>(boxHalfSize) <= sphCenter - sphere.Radius) and
			(sphCenter + sphere.Radius <= boost::qvm::A<I>(boxHalfSize));
	}

	template <int I>
	inline bool BoxSphereIntersectionCheck(const boost::qvm::vec<Length, 3> &boxHalfSize, const Sphere &sphere)
	{
		const auto sphCenter = boost::qvm::A<I>(sphere.Center);

		return
			(-boost::qvm::A<I>(boxHalfSize) <= sphCenter + sphere.Radius) and
			(sphCenter - sphere.Radius <= boost::qvm::A<I>(boxHalfSize));
	}
}

#endif
