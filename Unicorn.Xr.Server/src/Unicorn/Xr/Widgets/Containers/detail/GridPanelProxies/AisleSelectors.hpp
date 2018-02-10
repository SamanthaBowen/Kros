#ifndef Unicorn_Xr_Widgets_Containers_detail_GridPanelProxies_AisleSelectors_hpp
#define Unicorn_Xr_Widgets_Containers_detail_GridPanelProxies_AisleSelectors_hpp

#include "Aisles.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Containers
{
	class GridPanel::SecondaryAisleSelector
	{
		friend class GridPanel;

		public:
			SecondaryAisleSelector(const SecondaryAisleSelector &) = delete;

			SecondaryAisle operator[](size_t p);
			PrimaryAisleSelector operator[](std::nullopt_t p);

			void InsertPrimaryAisle(size_t s);
			void InsertPrimaryAisle(size_t s, const std::vector<std::shared_ptr<Widget>> &widgets);
			void InsertSecondaryAisle(size_t p);
			void InsertSecondaryAisle(size_t p, const std::vector<std::shared_ptr<Widget>> &widgets);

			void RemovePrimaryAisle(size_t s);
			void RemoveSecondaryAisle(size_t p);
		private:
			GridPanel *mGridPanel;

			SecondaryAisleSelector(GridPanel *gridPanel);
	};

	class GridPanel::PrimaryAisleSelector
	{
		friend class GridPanel;

		public:
			PrimaryAisleSelector(const PrimaryAisleSelector &) = delete;

			PrimaryAisle operator[](size_t s);
			SecondaryAisleSelector operator[](std::nullopt_t s);
		private:
			GridPanel *mGridPanel;

			PrimaryAisleSelector(GridPanel *gridPanel);
	};
}
}
}
}

#include "Aisles.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Containers
{
	inline GridPanel::SecondaryAisleSelector::SecondaryAisleSelector(GridPanel *gridPanel) :
		mGridPanel(gridPanel)
	{
	}

	inline GridPanel::SecondaryAisle GridPanel::SecondaryAisleSelector::operator [](size_t p)
	{
		return SecondaryAisle(mGridPanel, p);
	}

	inline GridPanel::PrimaryAisleSelector GridPanel::SecondaryAisleSelector::operator [](std::nullopt_t p)
	{
		return PrimaryAisleSelector(mGridPanel);
	}

	inline void GridPanel::SecondaryAisleSelector::InsertPrimaryAisle(size_t s)
	{
		InsertPrimaryAisle(s, {});
	}

	inline void GridPanel::SecondaryAisleSelector::InsertSecondaryAisle(size_t p)
	{
		InsertSecondaryAisle(p, {});
	}

	inline GridPanel::PrimaryAisleSelector::PrimaryAisleSelector(GridPanel *gridPanel) :
		mGridPanel(gridPanel)
	{
	}

	inline GridPanel::PrimaryAisle GridPanel::PrimaryAisleSelector::operator [](size_t s)
	{
		return PrimaryAisle(mGridPanel, s);
	}

	inline GridPanel::SecondaryAisleSelector GridPanel::PrimaryAisleSelector::operator [](std::nullopt_t s)
	{
		return SecondaryAisleSelector(mGridPanel);
	}
}
}
}
}

#endif
