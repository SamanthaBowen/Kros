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

#ifndef Kros_XrUi_Geolocation_Earth_hpp
#define Kros_XrUi_Geolocation_Earth_hpp

#include <Kros/Aux/Geolocation/Status.hpp>

#include "Kros/XrUi/Entity.hpp"
#include "Kros/XrUi/MovableEntity.hpp"

namespace Kros::XrUi
{
	class XrUiSession;

	namespace Geolocation
	{
		class EarthView;

		//! \brief Represents the Earth, to which Entites may be added by geolocation positions.
		class Earth :
			public Entity
		{
			friend XrUi::XrUiSession;
			friend XrUi::Geolocation::EarthView;

			public:
				/*!
					\brief Add an Entity at the given geolocation position and orientation.

					\param status The geolocation position and orientation.
				*/
				template <typename E>
				const std::shared_ptr<E> &AddLandmark(const std::shared_ptr<E> &entity, const Aux::Geolocation::Status &status);

				/*!
					\brief Add an Entity at the given geolocation position.

					\param location The geolocation position.
				*/
				template <typename E>
				const std::shared_ptr<E> &AddLandmark(const std::shared_ptr<E> &entity, const Aux::Geolocation::Location &location);

				void RemoveLandmark(const std::shared_ptr<MovableEntity> &entity);

				//! \brief Get the child's geolocation position and orientation.
				Aux::Geolocation::Status GetLandmarkStatus(const std::shared_ptr<MovableEntity> &entity) const;

				void MoveLandmark(const std::shared_ptr<MovableEntity> &entity, const Aux::Geolocation::Status &status);
				void MoveLandmark(const std::shared_ptr<MovableEntity> &entity, const Aux::Geolocation::Location &location);
			private:
				Earth();

				void AddLandmarkImpl(const std::shared_ptr<MovableEntity> &entity, const Aux::Geolocation::Status &status);
		};

		template <typename E>
		inline const std::shared_ptr<E> &Earth::AddLandmark(const std::shared_ptr<E> &entity, const Aux::Geolocation::Status &status)
		{
			AddLandmarkImpl(entity, status);
			return entity;
		}

		template <typename E>
		inline const std::shared_ptr<E> &Earth::AddLandmark(const std::shared_ptr<E> &entity, const Aux::Geolocation::Location &location)
		{
			return AddLandmark(entity, Aux::Geolocation::Status(location));
		}

		inline void Earth::MoveLandmark(const std::shared_ptr<MovableEntity> &entity, const Aux::Geolocation::Location &location)
		{
			MoveLandmark(entity, Aux::Geolocation::Status(location));
		}
	}
}

#endif
