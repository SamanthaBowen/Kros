#ifndef Unicorn_Sdk_Simulator_Mockups_Navigator_Minimap_hpp
#define Unicorn_Sdk_Simulator_Mockups_Navigator_Minimap_hpp

#include <Unicorn/Aux/Geolocation/Measurer.hpp>

#include <Unicorn/Xr/Widgets/Widget.hpp>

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
}

namespace Unicorn::Sdk::Simulator::Mockups::Navigator
{
	class Minimap :
		public Xr::Widgets::Widget
	{
		public:
			Minimap(const std::shared_ptr<Aux::Geolocation::Measurer> &measurer, bool centeredOnYou = true);

			void AddPath(const Aux::Geolocation::Location &start, const Aux::Geolocation::Location &end);
		private:
			class Map :
				public Xr::MovableEntity
			{
				friend Navigator::Minimap;
			};

			std::shared_ptr<Aux::Geolocation::Measurer> mMeasurer;
			bool mCenteredOnYou;
			Aux::Geolocation::Location mMapOrigin;
			std::shared_ptr<Xr::detail::Parts::IsoscelesTriangularPrism> mYou;
			std::shared_ptr<Map> mMap;
			std::shared_ptr<Xr::Widgets::Features::PictureView> mPictureView;

			boost::signals2::scoped_connection mStatusChangedConnection;

			void HandleStatusChanged(const Aux::Geolocation::Status &newStatus);
	};
}

#endif
