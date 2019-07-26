#ifndef Unicorn_Xr_Widgets_Containers_detail_GridSpaceProxies_Aisles_hpp
#define Unicorn_Xr_Widgets_Containers_detail_GridSpaceProxies_Aisles_hpp

#include "Slices.hpp"

namespace Unicorn::Xr::Widgets::Containers
{
	class GridSpace::Cell
	{
		friend class GridSpace::PrimaryAisle;
		friend class GridSpace::SecondaryAisle;
		friend class GridSpace::TertiaryAisle;

		public:
			Widget &operator *();
			Widget *operator ->();
			operator Widget*();

			Widget *operator =(Widget *rhs);
			const std::shared_ptr<Widget> &operator =(const std::shared_ptr<Widget> &rhs);

			template <typename W>
			void operator =(std::unique_ptr<W> &&rhs);
		private:
			GridSpace *mGridSpace;
			size_t mP, mS, mT;

			Cell(GridSpace *gridSpace, size_t p, size_t s, size_t t);

			void Set(std::unique_ptr<Widget> &&rhs);
	};

	class GridSpace::PrimaryAisle
	{
		friend class GridSpace::SecondarySlice;
		friend class GridSpace::TertiarySlice::PrimaryAisleSelector;

		public:
			PrimaryAisle(const PrimaryAisle &) = delete;

			Cell operator[](size_t p);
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

			Cell operator[](size_t s);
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

			Cell operator[](size_t t);
		private:
			GridSpace *mGridSpace;
			size_t mP, mS;

			TertiaryAisle(GridSpace *gridSpace, size_t p, size_t s);
	};

	inline GridSpace::PrimaryAisle::PrimaryAisle(GridSpace *gridSpace, size_t s, size_t t) :
		mGridSpace(gridSpace), mS(s), mT(t)
	{
	}

	inline GridSpace::Cell GridSpace::PrimaryAisle::operator [](size_t p)
	{
		return Cell(mGridSpace, p, mS, mT);
	}

	inline GridSpace::SecondaryAisle::SecondaryAisle(GridSpace *gridSpace, size_t t, size_t p) :
		mGridSpace(gridSpace), mT(t), mP(p)
	{
	}

	inline GridSpace::Cell GridSpace::SecondaryAisle::operator [](size_t s)
	{
		return Cell(mGridSpace, mP, s, mT);
	}

	inline GridSpace::TertiaryAisle::TertiaryAisle(GridSpace *gridSpace, size_t p, size_t s) :
		mGridSpace(gridSpace), mP(p), mS(s)
	{
	}

	inline GridSpace::Cell GridSpace::TertiaryAisle::operator [](size_t t)
	{
		return Cell(mGridSpace, mP, mS, t);
	}

	inline GridSpace::Cell::Cell(GridSpace *gridSpace, size_t p, size_t s, size_t t) :
		mGridSpace(gridSpace), mP(p), mS(s), mT(t)
	{
	}

	inline Widget &GridSpace::Cell::operator *()
	{
		return *static_cast<Widget*>(*this);
	}

	inline Widget *GridSpace::Cell::operator ->()
	{
		return static_cast<Widget*>(*this);
	}

	template <typename W>
	inline void GridSpace::Cell::operator =(std::unique_ptr<W> &&rhs)
	{
		Set(std::move(rhs));
	}
}

#endif
