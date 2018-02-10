#ifndef Unicorn_Xr_Widgets_Containers_detail_GridPanelProxies_Aisles_hpp
#define Unicorn_Xr_Widgets_Containers_detail_GridPanelProxies_Aisles_hpp

#include "AisleSelectors.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Containers
{
	class GridPanel::PrimaryAisle
	{
		friend class GridPanel::PrimaryAisleSelector;

		public:
			PrimaryAisle(const PrimaryAisle &) = delete;

			std::shared_ptr<Widget> operator[](size_t p);
		private:
			GridPanel *mGridPanel;
			size_t mS;

			PrimaryAisle(GridPanel *gridPanel, size_t s);
	};

	class GridPanel::SecondaryAisle
	{
		friend class GridPanel::SecondaryAisleSelector;

		public:
			SecondaryAisle(const SecondaryAisle &) = delete;

			std::shared_ptr<Widget> operator[](size_t s);
		private:
			GridPanel *mGridPanel;
			size_t mP;

			SecondaryAisle(GridPanel *gridPanel, size_t p);
	};

	inline GridPanel::PrimaryAisle::PrimaryAisle(GridPanel *gridPanel, size_t s) :
		mGridPanel(gridPanel), mS(s)
	{
	}

	inline GridPanel::SecondaryAisle::SecondaryAisle(GridPanel *gridPanel, size_t p) :
		mGridPanel(gridPanel), mP(p)
	{
	}
}
}
}
}

#endif
