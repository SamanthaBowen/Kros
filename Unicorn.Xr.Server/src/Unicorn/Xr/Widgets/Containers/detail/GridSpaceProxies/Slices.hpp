#ifndef Unicorn_Xr_Widgets_Containers_detail_GridSpaceProxies_Slices_hpp
#define Unicorn_Xr_Widgets_Containers_detail_GridSpaceProxies_Slices_hpp

#include "SliceSelectors.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Containers
{
	class GridSpace::PrimarySlice
	{
		friend class GridSpace::PrimarySliceSelector;

		public:
			class SecondaryAisleSelector;

			PrimarySlice(const PrimarySlice &) = delete;

			TertiaryAisle operator[](size_t s);
			SecondaryAisleSelector operator[](std::nullopt_t s);

			// TODO: Return created Aisle.
			// TODO: Is is actually a symptom of a general problem of proxies getting invalidated by operations.
			void InsertSecondaryAisle(size_t t);
			void InsertSecondaryAisle(size_t t, const std::vector<std::shared_ptr<Widget>> &widgets);
			void InsertTertiaryAisle(size_t s);
			void InsertTertiaryAisle(size_t s, const std::vector<std::shared_ptr<Widget>> &widgets);

			void RemoveSecondaryAisle(size_t t);
			void RemoveTertiaryAisle(size_t s);
		private:
			GridSpace *mGridSpace;
			size_t mP;

			PrimarySlice(GridSpace *gridSpace, size_t p);
	};

	class GridSpace::SecondarySlice
	{
		friend class GridSpace::SecondarySliceSelector;

		public:
			class TertiaryAisleSelector;

			SecondarySlice(const SecondarySlice &) = delete;

			PrimaryAisle operator[](size_t t);
			TertiaryAisleSelector operator[](std::nullopt_t t);

			void InsertPrimaryAisle(size_t t);
			void InsertPrimaryAisle(size_t t, const std::vector<std::shared_ptr<Widget>> &widgets);
			void InsertTertiaryAisle(size_t p);
			void InsertTertiaryAisle(size_t p, const std::vector<std::shared_ptr<Widget>> &widgets);

			void RemovePrimaryAisle(size_t t);
			void RemoveTertiaryAisle(size_t p);
		private:
			GridSpace *mGridSpace;
			size_t mS;

			SecondarySlice(GridSpace *gridSpace, size_t s);
	};

	class GridSpace::TertiarySlice
	{
		friend class GridSpace::TertiarySliceSelector;

		public:
			class PrimaryAisleSelector;

			TertiarySlice(const TertiarySlice &) = delete;

			SecondaryAisle operator[](size_t p);
			PrimaryAisleSelector operator[](std::nullopt_t p);

			void InsertPrimaryAisle(size_t s);
			void InsertPrimaryAisle(size_t s, const std::vector<std::shared_ptr<Widget>> &widgets);
			void InsertSecondaryAisle(size_t p);
			void InsertSecondaryAisle(size_t p, const std::vector<std::shared_ptr<Widget>> &widgets);

			void RemovePrimaryAisle(size_t s);
			void RemoveSecondaryAisle(size_t p);
		private:
			GridSpace *mGridSpace;
			size_t mT;

			TertiarySlice(GridSpace *gridSpace, size_t s);
	};
}
}
}
}

#include "AisleSelectors.hpp"
#include "Aisles.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Containers
{
	inline GridSpace::PrimarySlice::PrimarySlice(GridSpace *gridSpace, size_t p) :
		mGridSpace(gridSpace), mP(p)
	{
	}

	inline GridSpace::TertiaryAisle GridSpace::PrimarySlice::operator[](size_t s)
	{
		return TertiaryAisle(mGridSpace, mP, s);
	}

	inline GridSpace::PrimarySlice::SecondaryAisleSelector GridSpace::PrimarySlice::operator[](std::nullopt_t s)
	{
		return SecondaryAisleSelector(mGridSpace, mP);
	}

	inline void GridSpace::PrimarySlice::InsertSecondaryAisle(size_t t)
	{
		InsertSecondaryAisle(t, {});
	}

	inline void GridSpace::PrimarySlice::InsertTertiaryAisle(size_t s)
	{
		InsertTertiaryAisle(s, {});
	}

	inline GridSpace::SecondarySlice::SecondarySlice(GridSpace *gridSpace, size_t s) :
		mGridSpace(gridSpace), mS(s)
	{
	}

	inline GridSpace::PrimaryAisle GridSpace::SecondarySlice::operator[](size_t t)
	{
		return PrimaryAisle(mGridSpace, mS, t);
	}

	inline void GridSpace::SecondarySlice::InsertPrimaryAisle(size_t t)
	{
		InsertPrimaryAisle(t, {});
	}

	inline void GridSpace::SecondarySlice::InsertTertiaryAisle(size_t p)
	{
		InsertTertiaryAisle(p, {});
	}

	inline GridSpace::SecondarySlice::TertiaryAisleSelector GridSpace::SecondarySlice::operator[](std::nullopt_t t)
	{
		return TertiaryAisleSelector(mGridSpace, mS);
	}

	inline GridSpace::TertiarySlice::TertiarySlice(GridSpace *gridSpace, size_t t) :
		mGridSpace(gridSpace), mT(t)
	{
	}

	inline GridSpace::SecondaryAisle GridSpace::TertiarySlice::operator[](size_t p)
	{
		return SecondaryAisle(mGridSpace, mT, p);
	}

	inline GridSpace::TertiarySlice::PrimaryAisleSelector GridSpace::TertiarySlice::operator[](std::nullopt_t p)
	{
		return PrimaryAisleSelector(mGridSpace, mT);
	}

	inline void GridSpace::TertiarySlice::InsertPrimaryAisle(size_t s)
	{
		InsertPrimaryAisle(s, {});
	}

	inline void GridSpace::TertiarySlice::InsertSecondaryAisle(size_t p)
	{
		InsertSecondaryAisle(p, {});
	}
}
}
}
}

#endif
