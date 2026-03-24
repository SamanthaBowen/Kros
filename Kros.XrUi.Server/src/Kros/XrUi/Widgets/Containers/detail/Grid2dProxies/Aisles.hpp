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

#ifndef Kros_XrUi_Widgets_Containers_detail_Grid2dProxies_Aisles_hpp
#define Kros_XrUi_Widgets_Containers_detail_Grid2dProxies_Aisles_hpp

#include "AisleSelectors.hpp"

namespace Kros::XrUi::Widgets::Containers
{
	class Grid2dContainer::Cell
	{
		friend class Grid2dContainer::PrimaryAisle;
		friend class Grid2dContainer::SecondaryAisle;

		public:
			Widget &operator *();
			Widget *operator ->();
			operator Widget*();

			Widget *operator =(Widget *rhs);
			const std::shared_ptr<Widget> &operator =(const std::shared_ptr<Widget> &rhs);

			template <typename W>
			void operator =(std::unique_ptr<W> &&rhs);
		private:
			Grid2dContainer *mGridContainer;
			size_t mP, mS;

			Cell(Grid2dContainer *gridContainer, size_t p, size_t s);

			void Set(std::unique_ptr<Widget> &&rhs);
	};

	class Grid2dContainer::PrimaryAisle
	{
		friend class Grid2dContainer::PrimaryAisleSelector;
		friend class Grid2dContainer::SecondaryAisleSelector;

		public:
			PrimaryAisle(const PrimaryAisle &) = delete;

			Cell operator[](size_t p);
		private:
			Grid2dContainer *mGridContainer;
			size_t mS;

			PrimaryAisle(Grid2dContainer *gridContainer, size_t s);
	};

	class Grid2dContainer::SecondaryAisle
	{
		friend class Grid2dContainer::SecondaryAisleSelector;

		public:
			SecondaryAisle(const SecondaryAisle &) = delete;

			Cell operator[](size_t s);
		private:
			Grid2dContainer *mGridContainer;
			size_t mP;

			SecondaryAisle(Grid2dContainer *gridContainer, size_t p);
	};

	inline Grid2dContainer::PrimaryAisle::PrimaryAisle(Grid2dContainer *gridContainer, size_t s) :
		mGridContainer(gridContainer), mS(s)
	{
	}

	inline Grid2dContainer::Cell Grid2dContainer::PrimaryAisle::operator [](size_t p)
	{
		return Cell(mGridContainer, p, mS);
	}

	inline Grid2dContainer::SecondaryAisle::SecondaryAisle(Grid2dContainer *gridContainer, size_t p) :
		mGridContainer(gridContainer), mP(p)
	{
	}

	inline Grid2dContainer::Cell Grid2dContainer::SecondaryAisle::operator [](size_t s)
	{
		return Cell(mGridContainer, mP, s);
	}

	inline Grid2dContainer::Cell::Cell(Grid2dContainer *gridContainer, size_t p, size_t s) :
		mGridContainer(gridContainer), mP(p), mS(s)
	{
	}

	inline Widget &Grid2dContainer::Cell::operator *()
	{
		return *static_cast<Widget*>(*this);
	}

	inline Widget *Grid2dContainer::Cell::operator ->()
	{
		return static_cast<Widget*>(*this);
	}

	template <typename W>
	inline void Grid2dContainer::Cell::operator =(std::unique_ptr<W> &&rhs)
	{
		Set(std::move(rhs));
	}
}

#endif
