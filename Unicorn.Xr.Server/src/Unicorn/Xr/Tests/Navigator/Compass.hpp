#ifndef Unicorn_Xr_Tests_Navigator_Compass_hpp
#define Unicorn_Xr_Tests_Navigator_Compass_hpp

#include <Unicorn/Aux/Geolocation/Location.hpp>

#include "Unicorn/Xr/Widgets/Widget.hpp"

namespace Unicorn::Xr
{
	namespace Geolocation
	{
		class Earth;
	}

	namespace Tests::Navigator
	{
		class Compass :
			public Widgets::Widget
		{
			public:
				Compass(const std::shared_ptr<Xr::Geolocation::Earth> &earth);
				Compass(const std::shared_ptr<Xr::Geolocation::Earth> &earth, const Aux::Geolocation::Location &target);
			private:
				std::shared_ptr<Xr::Geolocation::Earth> mEarth;
				Aux::Geolocation::Location mTarget;
				std::shared_ptr<Widgets::Widget> mAffixedWidget;

				boost::signals2::scoped_connection mEarthMovedConnection;

				void HandleEarthMoved(const Pose &newPose);
		};
	}
}

#endif
