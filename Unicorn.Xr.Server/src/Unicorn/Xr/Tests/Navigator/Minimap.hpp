#ifndef Unicorn_Xr_Tests_Navigator_Minimap_hpp
#define Unicorn_Xr_Tests_Navigator_Minimap_hpp

#include <Unicorn/Aux/Geolocation/Measurer.hpp>

#include "Unicorn/Xr/Widgets/Widget.hpp"

namespace Unicorn::Xr
{
	namespace detail::Parts
	{
		class IsoscelesTriangularPrism;
	}

	namespace Widgets::Features
	{
		class PictureView;
	}

	namespace Tests::Navigator
	{
		class Minimap :
			public Widgets::Widget
		{
			public:
				Minimap(const std::shared_ptr<Aux::Geolocation::Measurer> &measurer, bool centeredOnYou = true);

				void AddPath(const Aux::Geolocation::Location &start, const Aux::Geolocation::Location &end);
			private:
				class Map :
					public MovableEntity
				{
					friend Navigator::Minimap;
				};

				std::shared_ptr<Aux::Geolocation::Measurer> mMeasurer;
				bool mCenteredOnYou;
				Aux::Geolocation::Location mMapOrigin;
				std::shared_ptr<detail::Parts::IsoscelesTriangularPrism> mYou;
				std::shared_ptr<Map> mMap;
				std::shared_ptr<Widgets::Features::PictureView> mPictureView;

				boost::signals2::scoped_connection mStatusChangedConnection;

				void HandleStatusChanged(const Aux::Geolocation::Status &newStatus);
		};
	}
}

#endif
