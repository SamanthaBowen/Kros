#ifndef Unicorn_Sdk_Simulator_Mockups_Navigator_Minimap_hpp
#define Unicorn_Sdk_Simulator_Mockups_Navigator_Minimap_hpp

#include <Unicorn/Aux/Geolocation/Measurer.hpp>

#include <Unicorn/Xr/detail/Parts/IsoscelesTriangularPrism.hpp>
#include <Unicorn/Xr/Widgets/Widget.hpp>
#include <Unicorn/Xr/Widgets/Features/PictureView.hpp>

namespace Unicorn::Sdk::Simulator::Mockups::Navigator
{
	class Minimap :
		public Xr::Widgets::Widget
	{
		public:
			Minimap(const std::shared_ptr<Aux::Geolocation::Measurer> &measurer, bool centeredOnYou = true);

			void AddPath(const Aux::Geolocation::Location &start, const Aux::Geolocation::Location &end);
		protected:
			virtual void HandleThemeChanged() override;
		private:
			class Map :
				public Xr::MovableEntity
			{
				friend Navigator::Minimap;
			};

			std::shared_ptr<Aux::Geolocation::Measurer> mMeasurer;
			bool mCenteredOnYou;
			Aux::Geolocation::Location mMapOrigin;
			std::unique_ptr<Xr::detail::Parts::IsoscelesTriangularPrism> mYou;
			std::unique_ptr<Map> mMap;
			std::unique_ptr<Xr::Widgets::Features::PictureView> mPictureView;

			boost::signals2::scoped_connection mStatusChangedConnection;

			void HandleStatusChanged(const Aux::Geolocation::Status &newStatus);
	};
}

#endif
