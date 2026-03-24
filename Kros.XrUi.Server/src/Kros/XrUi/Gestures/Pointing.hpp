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

#ifndef Kros_XrUi_Gestures_Pointing_hpp
#define Kros_XrUi_Gestures_Pointing_hpp

#include <boost/signals2/signal.hpp>
#include <Kros/Utils/Geometry/Ray.hpp>

#include "Gesture.hpp"

namespace Kros::XrUi::Gestures
{
	//! \brief Represents a pointing gesture.
	class Pointing :
		public Gesture
	{
		public:
			std::optional<Utils::Geometry::Ray> GetRayRelativeTo(Geometry::Space space) const;
		protected:
			Geometry::Space mSpace;
			Utils::Geometry::Ray mRay;

			Pointing(Viewer *viewer, Geometry::Space space);
			Pointing(Viewer *viewer, Geometry::Space space, const Utils::Geometry::Ray &ray);
		private:
			std::unordered_map<Entity*, boost::signals2::scoped_connection> mEnteredEntities;

			virtual void InjectInto(Root *root) override;

			bool TryEnter(Entity *entity);
			bool TryEnter(Entity *entity, bool contacts);
			void Exit(Entity *entity);
	};

	class AbsolutePointing :
		public Pointing
	{
		public:
			AbsolutePointing(Viewer *viewer, Geometry::Space space);
			AbsolutePointing(Viewer *viewer, Geometry::Space space, const Utils::Geometry::Ray &ray);

			using Gesture::Unmake;

			void SetRay(const Utils::Geometry::Ray &ray);
	};
}

#endif
