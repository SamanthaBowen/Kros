#ifndef Unicorn_Xr_Widgets_Containers_detail_GridSpaceProxies_Aisles_hpp
#define Unicorn_Xr_Widgets_Containers_detail_GridSpaceProxies_Aisles_hpp

#include "Slices.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Containers
{
	class GridSpace::PrimaryAisle
	{
		friend class GridSpace::SecondarySlice;
		friend class GridSpace::TertiarySlice::PrimaryAisleSelector;

		public:
			PrimaryAisle(const PrimaryAisle &) = delete;

			std::shared_ptr<Widget> operator[](size_t p);
		private:
			GridSpace *mGridSpace;
			size_t mS, mT;

			PrimaryAisle(GridSpace *gridSpace, size_t s, size_t t);
	};

	class GridSpace::SecondaryAisle
	{
		friend class GridSpace::TertiarySlice;
		friend class GridSpace::PrimarySlice::SecondaryAisleSelector;

		public:
			SecondaryAisle(const SecondaryAisle &) = delete;

			std::shared_ptr<Widget> operator[](size_t s);
		private:
			GridSpace *mGridSpace;
			size_t mT, mP;

			SecondaryAisle(GridSpace *gridSpace, size_t t, size_t p);
	};

	class GridSpace::TertiaryAisle
	{
		friend class GridSpace::PrimarySlice;
		friend class GridSpace::SecondarySlice::TertiaryAisleSelector;

		public:
			TertiaryAisle(const TertiaryAisle &) = delete;

			std::shared_ptr<Widget> operator[](size_t t);
		private:
			GridSpace *mGridSpace;
			size_t mP, mS;

			TertiaryAisle(GridSpace *gridSpace, size_t p, size_t s);
	};

	inline GridSpace::PrimaryAisle::PrimaryAisle(GridSpace *gridSpace, size_t s, size_t t) :
		mGridSpace(gridSpace), mS(s), mT(t)
	{
	}

	inline GridSpace::SecondaryAisle::SecondaryAisle(GridSpace *gridSpace, size_t t, size_t p) :
		mGridSpace(gridSpace), mT(t), mP(p)
	{
	}

	inline GridSpace::TertiaryAisle::TertiaryAisle(GridSpace *gridSpace, size_t p, size_t s) :
		mGridSpace(gridSpace), mP(p), mS(s)
	{
	}
}
}
}
}

#endif
