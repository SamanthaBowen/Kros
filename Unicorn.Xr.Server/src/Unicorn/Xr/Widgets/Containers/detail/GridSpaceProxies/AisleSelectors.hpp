#ifndef Unicorn_Xr_Widgets_Containers_detail_GridSpaceProxies_AisleSelectors_hpp
#define Unicorn_Xr_Widgets_Containers_detail_GridSpaceProxies_AisleSelectors_hpp

#include "Slices.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Containers
{
	class GridSpace::PrimarySlice::SecondaryAisleSelector
	{
		friend class GridSpace::PrimarySlice;

		public:
			SecondaryAisleSelector(const SecondaryAisleSelector &) = delete;

			SecondaryAisle operator[](size_t t);
			PrimarySlice operator[](std::nullopt_t t);
		private:
			GridSpace *mGridSpace;
			size_t mP;

			SecondaryAisleSelector(GridSpace *gridSpace, size_t p);
	};

	class GridSpace::SecondarySlice::TertiaryAisleSelector
	{
		friend class GridSpace::SecondarySlice;

		public:
			TertiaryAisleSelector(const TertiaryAisleSelector &) = delete;

			TertiaryAisle operator[](size_t p);
			SecondarySlice operator[](std::nullopt_t p);
		private:
			GridSpace *mGridSpace;
			size_t mS;

			TertiaryAisleSelector(GridSpace *gridSpace, size_t s);
	};

	class GridSpace::TertiarySlice::PrimaryAisleSelector
	{
		friend class GridSpace::TertiarySlice;

		public:
			PrimaryAisleSelector(const PrimaryAisleSelector &) = delete;

			PrimaryAisle operator[](size_t s);
			TertiarySlice operator[](std::nullopt_t s);
		private:
			GridSpace *mGridSpace;
			size_t mT;

			PrimaryAisleSelector(GridSpace *gridSpace, size_t t);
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
	inline GridSpace::PrimarySlice::SecondaryAisleSelector::SecondaryAisleSelector(GridSpace *gridSpace, size_t p) :
		mGridSpace(gridSpace), mP(p)
	{
	}

	inline GridSpace::SecondaryAisle GridSpace::PrimarySlice::SecondaryAisleSelector::operator [](size_t t)
	{
		return SecondaryAisle(mGridSpace, t, mP);
	}

	inline GridSpace::PrimarySlice GridSpace::PrimarySlice::SecondaryAisleSelector::operator [](std::nullopt_t t)
	{
		return PrimarySlice(mGridSpace, mP);
	}

	inline GridSpace::SecondarySlice::TertiaryAisleSelector::TertiaryAisleSelector(GridSpace *gridSpace, size_t s) :
		mGridSpace(gridSpace), mS(s)
	{
	}

	inline GridSpace::TertiaryAisle GridSpace::SecondarySlice::TertiaryAisleSelector::operator [](size_t p)
	{
		return TertiaryAisle(mGridSpace, p, mS);
	}

	inline GridSpace::SecondarySlice GridSpace::SecondarySlice::TertiaryAisleSelector::operator [](std::nullopt_t p)
	{
		return SecondarySlice(mGridSpace, mS);
	}

	inline GridSpace::TertiarySlice::PrimaryAisleSelector::PrimaryAisleSelector(GridSpace *gridSpace, size_t t) :
		mGridSpace(gridSpace), mT(t)
	{
	}

	inline GridSpace::PrimaryAisle GridSpace::TertiarySlice::PrimaryAisleSelector::operator [](size_t s)
	{
		return PrimaryAisle(mGridSpace, s, mT);
	}

	inline GridSpace::TertiarySlice GridSpace::TertiarySlice::PrimaryAisleSelector::operator [](std::nullopt_t s)
	{
		return TertiarySlice(mGridSpace, mT);
	}
}
}
}
}

#endif
