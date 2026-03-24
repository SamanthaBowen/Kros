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

#ifndef Kros_XrUi_Scenes_Renderers_detail_OgreClassic_Bounds_hpp
#define Kros_XrUi_Scenes_Renderers_detail_OgreClassic_Bounds_hpp

namespace Kros::XrUi::Scenes::detail::OgreClassic
{
	struct Bounds
	{
		static const Bounds Zero;
		static const Bounds Infinity;

		Ogre::AxisAlignedBox Box;
		Ogre::Real Radius;

		void Merge(const Bounds& bounds);
	};

	inline const Bounds Bounds::Zero
	{
		Ogre::AxisAlignedBox::Extent::EXTENT_NULL,
		0
	};

	inline const Bounds Bounds::Infinity
	{
		Ogre::AxisAlignedBox::Extent::EXTENT_INFINITE,
		std::numeric_limits<Ogre::Real>::infinity()
	};

	inline void Bounds::Merge(const Bounds& bounds)
	{
		Box.merge(bounds.Box);
		Radius = std::max(Radius, bounds.Radius);
	}
}

#endif
