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

#ifndef Kros_XrUi_Graphics_Picture_hpp
#define Kros_XrUi_Graphics_Picture_hpp

#include <memory>
#include <optional>

#include <boost/qvm/vec.hpp>

#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/length.hpp>

namespace Kros::XrUi::Graphics
{
	class RasterPicture;

	//! \brief Base class of pictures that are either rasterized, or can be rasterized.
	class Picture
	{
		protected:
			using Length = boost::units::quantity<boost::units::si::length>;
			using Density = decltype(1.0 / std::declval<Length>());
		public:
			virtual ~Picture() = default;

			virtual std::optional<boost::qvm::vec<Length, 2>> GetPhysicalSize() const = 0;

			//! \brief Generate a rasterized picture at at least the given pixel density.
			virtual std::shared_ptr<RasterPicture> Rasterize(Density minimumPixelDensity) const = 0;
	};
}

#include "RasterPicture.hpp"

#endif
