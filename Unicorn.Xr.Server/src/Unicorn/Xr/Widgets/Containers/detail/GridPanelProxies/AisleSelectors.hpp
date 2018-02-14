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

			PrimaryAisle InsertPrimaryAisle(size_t s);
			PrimaryAisle InsertPrimaryAisle(size_t s, const std::vector<std::shared_ptr<Widget>> &widgets);
			SecondaryAisle InsertSecondaryAisle(size_t p);
			SecondaryAisle InsertSecondaryAisle(size_t p, const std::vector<std::shared_ptr<Widget>> &widgets);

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

	inline GridPanel::PrimaryAisle GridPanel::SecondaryAisleSelector::InsertPrimaryAisle(size_t s)
	{
		return InsertPrimaryAisle(s, {});
	}

	inline GridPanel::SecondaryAisle GridPanel::SecondaryAisleSelector::InsertSecondaryAisle(size_t p)
	{
		return InsertSecondaryAisle(p, {});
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
