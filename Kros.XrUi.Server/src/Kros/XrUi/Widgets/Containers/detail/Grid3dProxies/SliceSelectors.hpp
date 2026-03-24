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

#ifndef Kros_XrUi_Widgets_Containers_detail_Grid3dProxies_SlicesSelectors_hpp
#define Kros_XrUi_Widgets_Containers_detail_Grid3dProxies_SlicesSelectors_hpp

#include "../../Grid3dContainer.hpp"

namespace Kros::XrUi::Widgets::Containers
{
	class Grid3dContainer::PrimarySliceSelector
	{
		friend Containers::Grid3dContainer;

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
			Grid3dContainer *mGridContainer;

			PrimarySliceSelector(Grid3dContainer *gridContainer);
	};

	class Grid3dContainer::SecondarySliceSelector
	{
		friend Grid3dContainer::PrimarySliceSelector;

		public:
			SecondarySliceSelector(const SecondarySliceSelector &) = delete;

			SecondarySlice operator[](size_t s);
			TertiarySliceSelector operator[](std::nullopt_t s);
		private:
			Grid3dContainer *mGridContainer;

			SecondarySliceSelector(Grid3dContainer *gridContainer);
	};

	class Grid3dContainer::TertiarySliceSelector
	{
		friend Grid3dContainer::SecondarySliceSelector;

		public:
			TertiarySliceSelector(const TertiarySliceSelector &) = delete;

			TertiarySlice operator[](size_t t);
			Grid3dContainer &operator[](std::nullopt_t t);
		private:
			Grid3dContainer *mGridContainer;

			TertiarySliceSelector(Grid3dContainer *gridContainer);
	};
}

#include "Slices.hpp"

namespace Kros::XrUi::Widgets::Containers
{
	inline Grid3dContainer::PrimarySliceSelector::PrimarySliceSelector(Grid3dContainer *gridContainer) :
		mGridContainer(gridContainer)
	{
	}

	inline Grid3dContainer::PrimarySlice Grid3dContainer::PrimarySliceSelector::operator [](size_t p)
	{
		return Grid3dContainer::PrimarySlice(mGridContainer, p);
	}

	inline Grid3dContainer::SecondarySliceSelector Grid3dContainer::PrimarySliceSelector::operator [](std::nullopt_t p)
	{
		return Grid3dContainer::SecondarySliceSelector(mGridContainer);
	}

	inline Grid3dContainer::SecondarySliceSelector::SecondarySliceSelector(Grid3dContainer *gridContainer) :
		mGridContainer(gridContainer)
	{
	}

	inline Grid3dContainer::SecondarySlice Grid3dContainer::SecondarySliceSelector::operator [](size_t s)
	{
		return Grid3dContainer::SecondarySlice(mGridContainer, s);
	}

	inline Grid3dContainer::TertiarySliceSelector Grid3dContainer::SecondarySliceSelector::operator [](std::nullopt_t s)
	{
		return Grid3dContainer::TertiarySliceSelector(mGridContainer);
	}

	inline Grid3dContainer::TertiarySliceSelector::TertiarySliceSelector(Grid3dContainer *gridContainer) :
		mGridContainer(gridContainer)
	{
	}

	inline Grid3dContainer::TertiarySlice Grid3dContainer::TertiarySliceSelector::operator [](size_t t)
	{
		return Grid3dContainer::TertiarySlice(mGridContainer, t);
	}

	inline Grid3dContainer &Grid3dContainer::TertiarySliceSelector::operator [](std::nullopt_t t)
	{
		return *mGridContainer;
	}
}

#endif
