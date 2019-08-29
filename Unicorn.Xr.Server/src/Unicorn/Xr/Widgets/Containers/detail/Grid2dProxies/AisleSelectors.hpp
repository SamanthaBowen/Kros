#ifndef Unicorn_Xr_Widgets_Containers_detail_Grid2dProxies_AisleSelectors_hpp
#define Unicorn_Xr_Widgets_Containers_detail_Grid2dProxies_AisleSelectors_hpp

#include "Aisles.hpp"

namespace Unicorn::Xr::Widgets::Containers
{
	class Grid2dContainer::SecondaryAisleSelector
	{
		friend class Grid2dContainer;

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
			Grid2dContainer *mGridContainer;

			SecondaryAisleSelector(Grid2dContainer *gridContainer);
	};

	class Grid2dContainer::PrimaryAisleSelector
	{
		friend class Grid2dContainer;

		public:
			PrimaryAisleSelector(const PrimaryAisleSelector &) = delete;

			PrimaryAisle operator[](size_t s);
			SecondaryAisleSelector operator[](std::nullopt_t s);
		private:
			Grid2dContainer *mGridContainer;

			PrimaryAisleSelector(Grid2dContainer *gridContainer);
	};
}

#include "Aisles.hpp"

namespace Unicorn::Xr::Widgets::Containers
{
	inline Grid2dContainer::SecondaryAisleSelector::SecondaryAisleSelector(Grid2dContainer *gridContainer) :
		mGridContainer(gridContainer)
	{
	}

	inline Grid2dContainer::SecondaryAisle Grid2dContainer::SecondaryAisleSelector::operator [](size_t p)
	{
		return SecondaryAisle(mGridContainer, p);
	}

	inline Grid2dContainer::PrimaryAisleSelector Grid2dContainer::SecondaryAisleSelector::operator [](std::nullopt_t p)
	{
		return PrimaryAisleSelector(mGridContainer);
	}

	inline Grid2dContainer::PrimaryAisle Grid2dContainer::SecondaryAisleSelector::InsertPrimaryAisle(size_t s)
	{
		return InsertPrimaryAisle(s, {});
	}

	inline Grid2dContainer::SecondaryAisle Grid2dContainer::SecondaryAisleSelector::InsertSecondaryAisle(size_t p)
	{
		return InsertSecondaryAisle(p, {});
	}

	inline Grid2dContainer::PrimaryAisleSelector::PrimaryAisleSelector(Grid2dContainer *gridContainer) :
		mGridContainer(gridContainer)
	{
	}

	inline Grid2dContainer::PrimaryAisle Grid2dContainer::PrimaryAisleSelector::operator [](size_t s)
	{
		return PrimaryAisle(mGridContainer, s);
	}

	inline Grid2dContainer::SecondaryAisleSelector Grid2dContainer::PrimaryAisleSelector::operator [](std::nullopt_t s)
	{
		return SecondaryAisleSelector(mGridContainer);
	}
}

#endif
