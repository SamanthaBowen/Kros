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

		class Earth :
			public Entity
		{
			friend Xr::XrUiSession;
			friend Xr::Geolocation::EarthView;

			public:
				template <typename E>
				const std::shared_ptr<E> &AddLandmark(const std::shared_ptr<E> &entity, const Aux::Geolocation::Status &status);

				template <typename E>
				const std::shared_ptr<E> &AddLandmark(const std::shared_ptr<E> &entity, const Aux::Geolocation::Location &location);

				void RemoveLandmark(const std::shared_ptr<MovableEntity> &entity);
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
			MoveLandmark(entity, Aux::Geolocation::Status(location, Aux::Geolocation::Orientation()));
		}
	}
}

#endif
