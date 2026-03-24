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

#ifndef Kros_XrUi_Scenes_Lighting_LightAttenuation_hpp
#define Kros_XrUi_Scenes_Lighting_LightAttenuation_hpp

namespace Kros::XrUi::Scenes
{
	struct LightAttenuation
	{
		// TODO: Use units.
		double Constant;
		double Linear;
		double Quadratic;

		constexpr LightAttenuation();
		constexpr LightAttenuation(double constant, double linear, double quadratic);
	};

	inline constexpr LightAttenuation::LightAttenuation() :
		Constant(0),
		Linear(0),
		Quadratic(1)
	{
	}

	inline constexpr LightAttenuation::LightAttenuation(double constant, double linear, double quadratic) :
		Constant(constant),
		Linear(linear),
		Quadratic(quadratic)
	{
	}
}

#endif
