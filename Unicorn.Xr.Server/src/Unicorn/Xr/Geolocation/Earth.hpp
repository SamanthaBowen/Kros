#ifndef Unicorn_Xr_Geolocation_Earth_hpp
#define Unicorn_Xr_Geolocation_Earth_hpp

#include <Unicorn/Aux/Geolocation/Status.hpp>

#include "Unicorn/Xr/Entity.hpp"
#include "Unicorn/Xr/MovableEntity.hpp"

namespace Unicorn::Xr
{
	class XrUiSession;

	namespace Geolocation
	{
		class EarthView;

		/*!
			\brief Represents the Earth, to which Entites may be added by geolocation positions.
		*/
		class Earth :
			public Entity
		{
			friend Xr::XrUiSession;
			friend Xr::Geolocation::EarthView;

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

				/*!
					\brief Get the child's geolocation position and orientation.
				*/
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
