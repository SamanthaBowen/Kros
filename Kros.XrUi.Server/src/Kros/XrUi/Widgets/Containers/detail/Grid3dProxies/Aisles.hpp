/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_XrUi_Widgets_Containers_detail_Grid3dProxies_Aisles_hpp
#define Kros_XrUi_Widgets_Containers_detail_Grid3dProxies_Aisles_hpp

#include "Slices.hpp"

namespace Kros::XrUi::Widgets::Containers
{
	class Grid3dContainer::Cell
	{
		friend Grid3dContainer::PrimaryAisle;
		friend Grid3dContainer::SecondaryAisle;
		friend Grid3dContainer::TertiaryAisle;

		public:
			Widget &operator *();
			Widget *operator ->();
			operator Widget*();

			Widget *operator =(Widget *rhs);
			const std::shared_ptr<Widget> &operator =(const std::shared_ptr<Widget> &rhs);

			template <typename W>
			void operator =(std::unique_ptr<W> &&rhs);
		private:
			Grid3dContainer *mGridContainer;
			size_t mP, mS, mT;

			Cell(Grid3dContainer *gridContainer, size_t p, size_t s, size_t t);

			void Set(std::unique_ptr<Widget> &&rhs);
	};

	class Grid3dContainer::PrimaryAisle
	{
		friend Grid3dContainer::SecondarySlice;
		friend Grid3dContainer::TertiarySlice::PrimaryAisleSelector;

		public:
			PrimaryAisle(const PrimaryAisle &) = delete;

			Cell operator[](size_t p);
		private:
			Grid3dContainer *mGridContainer;
			size_t mS, mT;

			PrimaryAisle(Grid3dContainer *gridContainer, size_t s, size_t t);
	};

	class Grid3dContainer::SecondaryAisle
	{
		friend Grid3dContainer::TertiarySlice;
		friend Grid3dContainer::PrimarySlice::SecondaryAisleSelector;

		public:
			SecondaryAisle(const SecondaryAisle &) = delete;

			Cell operator[](size_t s);
		private:
			Grid3dContainer *mGridContainer;
			size_t mT, mP;

			SecondaryAisle(Grid3dContainer *gridContainer, size_t t, size_t p);
	};

	class Grid3dContainer::TertiaryAisle
	{
		friend class Grid3dContainer::PrimarySlice;
		friend class Grid3dContainer::SecondarySlice::TertiaryAisleSelector;

		public:
			TertiaryAisle(const TertiaryAisle &) = delete;

			Cell operator[](size_t t);
		private:
			Grid3dContainer *mGridContainer;
			size_t mP, mS;

			TertiaryAisle(Grid3dContainer *gridContainer, size_t p, size_t s);
	};

	inline Grid3dContainer::PrimaryAisle::PrimaryAisle(Grid3dContainer *gridContainer, size_t s, size_t t) :
		mGridContainer(gridContainer), mS(s), mT(t)
	{
	}

	inline Grid3dContainer::Cell Grid3dContainer::PrimaryAisle::operator [](size_t p)
	{
		return Cell(mGridContainer, p, mS, mT);
	}

	inline Grid3dContainer::SecondaryAisle::SecondaryAisle(Grid3dContainer *gridContainer, size_t t, size_t p) :
		mGridContainer(gridContainer), mT(t), mP(p)
	{
	}

	inline Grid3dContainer::Cell Grid3dContainer::SecondaryAisle::operator [](size_t s)
	{
		return Cell(mGridContainer, mP, s, mT);
	}

	inline Grid3dContainer::TertiaryAisle::TertiaryAisle(Grid3dContainer *gridContainer, size_t p, size_t s) :
		mGridContainer(gridContainer), mP(p), mS(s)
	{
	}

	inline Grid3dContainer::Cell Grid3dContainer::TertiaryAisle::operator [](size_t t)
	{
		return Cell(mGridContainer, mP, mS, t);
	}

	inline Grid3dContainer::Cell::Cell(Grid3dContainer *gridContainer, size_t p, size_t s, size_t t) :
		mGridContainer(gridContainer), mP(p), mS(s), mT(t)
	{
	}

	inline Widget &Grid3dContainer::Cell::operator *()
	{
		return *static_cast<Widget*>(*this);
	}

	inline Widget *Grid3dContainer::Cell::operator ->()
	{
		return static_cast<Widget*>(*this);
	}

	template <typename W>
	inline void Grid3dContainer::Cell::operator =(std::unique_ptr<W> &&rhs)
	{
		Set(std::move(rhs));
	}
}

#endif
