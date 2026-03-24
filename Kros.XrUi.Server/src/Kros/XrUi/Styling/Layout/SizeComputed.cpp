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

#include "SizeComputed.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Styling;

SizeSemiresolved SizeComputed::Semiresolve(vec<Length, 3> automaticSize) const
{
	return
		{
			X.Semiresolve(boost::qvm::X(automaticSize)),
			Y.Semiresolve(boost::qvm::Y(automaticSize)),
			Z.Semiresolve(boost::qvm::Z(automaticSize))
		};
}

vec<Length, 3> SizeComputed::Resolve
(
	vec<Length, 3> automaticSize,
	vec<Length, 3> containerSize,
	vec<double, 3> containerTotalRatio
) const
{
	return
		{
			X.Resolve(boost::qvm::X(automaticSize), boost::qvm::X(containerSize), boost::qvm::X(containerTotalRatio)),
			Y.Resolve(boost::qvm::Y(automaticSize), boost::qvm::Y(containerSize), boost::qvm::Y(containerTotalRatio)),
			Z.Resolve(boost::qvm::Z(automaticSize), boost::qvm::Z(containerSize), boost::qvm::Z(containerTotalRatio))
		};
}

vec<Length, 3> SizeComputed::Resolve(vec<Length, 3> automaticSize) const
{
	return
		{
			X.Resolve(boost::qvm::X(automaticSize)),
			Y.Resolve(boost::qvm::Y(automaticSize)),
			Z.Resolve(boost::qvm::Z(automaticSize))
		};
}
