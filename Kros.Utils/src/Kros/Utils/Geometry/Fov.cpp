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

#include "Fov.hpp"

#include <boost/qvm/mat_access.hpp>

using namespace std;
using namespace boost::qvm;
using namespace Kros::Utils::Geometry;

mat<double, 4, 4> Fov::GetIntrinsicCameraMatrix() const
{
	const auto tanFovR = tan(Right);	// tan θ_R = s_R / f
	const auto tanFovL = tan(Left);		// tan θ_L = -s_L / f
	const auto tanFovT = tan(Top);		// tan θ_T = s_T / f
	const auto tanFovB = tan(Bottom);	// tan θ_B = -s_B / f

	const auto focalLengthByImageSizeX = 1.0 / (tanFovR - tanFovL);					// f / (s_R + s_L)
	const auto focalLengthByImageSizeY = 1.0 / (tanFovT - tanFovB);					// f / (s_T + s_B)
	const auto centerByImageSizeX = (-(tanFovR + tanFovL)/2)/(tanFovR - tanFovL);	// ( (s_L - s_R)/2 ) / (s_R + s_L)
	const auto centerByImageSizeY = (-(tanFovT + tanFovB)/2)/(tanFovT - tanFovB);	// ( (s_B - s_T)/2 ) / (s_T + s_B)

	mat<double, 4, 4> m;

	// A<Row, Column>
	A00(m) = focalLengthByImageSizeX;
	A01(m) = 0;
	A02(m) = centerByImageSizeX;
	A03(m) = 0;
	A10(m) = 0;
	A11(m) = focalLengthByImageSizeY;
	A12(m) = centerByImageSizeY;
	A13(m) = 0;
	A20(m) = 0;
	A21(m) = 0;
	A22(m) = 1;
	A23(m) = 0;
	A30(m) = 0;
	A31(m) = 0;
	A32(m) = 0;
	A33(m) = 1;

	return m;
}
