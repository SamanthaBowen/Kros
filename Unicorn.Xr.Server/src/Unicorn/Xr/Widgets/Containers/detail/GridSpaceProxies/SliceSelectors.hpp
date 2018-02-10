#ifndef Unicorn_Xr_Widgets_Containers_detail_GridSpaceProxies_SlicesSelectors_hpp
#define Unicorn_Xr_Widgets_Containers_detail_GridSpaceProxies_SlicesSelectors_hpp

#include "../../GridSpace.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Containers
{
	class GridSpace::PrimarySliceSelector
	{
		friend class Containers::GridSpace;

		public:
			PrimarySliceSelector(const PrimarySliceSelector &) = delete;

			PrimarySlice operator[](size_t p);
			SecondarySliceSelector operator[](std::nullopt_t s);

			void InsertPrimarySlice(size_t p);
			void InsertSecondarySlice(size_t s);
			void InsertTertiarySlice(size_t t);

			void RemovePrimarySlice(size_t p);
			void RemoveSecondarySlice(size_t s);
			void RemoveTertiarySlice(size_t t);
		private:
			GridSpace *mGridSpace;

			PrimarySliceSelector(GridSpace *gridSpace);
	};

	class GridSpace::SecondarySliceSelector
	{
		friend class GridSpace::PrimarySliceSelector;

		public:
			SecondarySliceSelector(const SecondarySliceSelector &) = delete;

			SecondarySlice operator[](size_t s);
			TertiarySliceSelector operator[](std::nullopt_t s);
		private:
			GridSpace *mGridSpace;

			SecondarySliceSelector(GridSpace *gridSpace);
	};

	class GridSpace::TertiarySliceSelector
	{
		friend class GridSpace::SecondarySliceSelector;

		public:
			TertiarySliceSelector(const TertiarySliceSelector &) = delete;

			TertiarySlice operator[](size_t t);
			GridSpace &operator[](std::nullopt_t t);
		private:
			GridSpace *mGridSpace;

			TertiarySliceSelector(GridSpace *gridSpace);
	};
}
}
}
}

#include "Slices.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Containers
{
	inline GridSpace::PrimarySliceSelector::PrimarySliceSelector(GridSpace *gridSpace) :
		mGridSpace(gridSpace)
	{
	}

	inline GridSpace::PrimarySlice GridSpace::PrimarySliceSelector::operator [](size_t p)
	{
		return GridSpace::PrimarySlice(mGridSpace, p);
	}

	inline GridSpace::SecondarySliceSelector GridSpace::PrimarySliceSelector::operator [](std::nullopt_t p)
	{
		return GridSpace::SecondarySliceSelector(mGridSpace);
	}

	inline GridSpace::SecondarySliceSelector::SecondarySliceSelector(GridSpace *gridSpace) :
		mGridSpace(gridSpace)
	{
	}

	inline GridSpace::SecondarySlice GridSpace::SecondarySliceSelector::operator [](size_t s)
	{
		return GridSpace::SecondarySlice(mGridSpace, s);
	}

	inline GridSpace::TertiarySliceSelector GridSpace::SecondarySliceSelector::operator [](std::nullopt_t s)
	{
		return GridSpace::TertiarySliceSelector(mGridSpace);
	}

	inline GridSpace::TertiarySliceSelector::TertiarySliceSelector(GridSpace *gridSpace) :
		mGridSpace(gridSpace)
	{
	}

	inline GridSpace::TertiarySlice GridSpace::TertiarySliceSelector::operator [](size_t t)
	{
		return GridSpace::TertiarySlice(mGridSpace, t);
	}

	inline GridSpace &GridSpace::TertiarySliceSelector::operator [](std::nullopt_t t)
	{
		return *mGridSpace;
	}
}
}
}
}

#endif
