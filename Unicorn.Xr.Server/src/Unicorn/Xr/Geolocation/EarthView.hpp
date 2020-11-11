#ifndef Unicorn_Xr_Geolocation_EarthView_hpp
#define Unicorn_Xr_Geolocation_EarthView_hpp

#include <Unicorn/Aux/Geolocation/Measurer.hpp>

#include "Earth.hpp"

namespace Unicorn::Xr::Geolocation
{
	/*!
		\brief Holds the Earth and places it relative to itself based on the given geolocation Measurer.

		Having multiples of these for the same Earth is not supported.
	*/
	class EarthView :
		public MovableEntity
	{
		public:
			/*!
				\brief Construct with the given Earth and geolocation Measurer for this.

				\param earth The Earth.
				\param originMeasuer The geolocation Measurer that provides the geolocation of this EarthView.
			*/
			EarthView(Earth *earth, const std::shared_ptr<Aux::Geolocation::Measurer> &originMeasurer);

			Earth *GetEarth();
		private:
			Earth *mEarth;
			std::shared_ptr<Aux::Geolocation::Measurer> mOriginMeasurer;

			const Pose mDefaultEarthPose;

			void HandleOriginStatusChanged(const Aux::Geolocation::Status &newStatus);
	};

	inline Earth *EarthView::GetEarth()
	{
		return mEarth;
	}
}

#endif
