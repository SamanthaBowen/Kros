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

#ifndef Kros_XrUi_Widgets_Containers_detail_Grid3dProxies_AisleSelectors_hpp
#define Kros_XrUi_Widgets_Containers_detail_Grid3dProxies_AisleSelectors_hpp

#include "Slices.hpp"

namespace Kros::XrUi::Widgets::Containers
{
	class Grid3dContainer::PrimarySlice::SecondaryAisleSelector
	{
		friend Grid3dContainer::PrimarySlice;

		public:
			SecondaryAisleSelector(const SecondaryAisleSelector &) = delete;

			SecondaryAisle operator[](size_t t);
			PrimarySlice operator[](std::nullopt_t t);
		private:
			Grid3dContainer *mGridContainer;
			size_t mP;

			SecondaryAisleSelector(Grid3dContainer *gridContainer, size_t p);
	};

	class Grid3dContainer::SecondarySlice::TertiaryAisleSelector
	{
		friend class Grid3dContainer::SecondarySlice;

		public:
			TertiaryAisleSelector(const TertiaryAisleSelector &) = delete;

			TertiaryAisle operator[](size_t p);
			SecondarySlice operator[](std::nullopt_t p);
		private:
			Grid3dContainer *mGridContainer;
			size_t mS;

			TertiaryAisleSelector(Grid3dContainer *gridContainer, size_t s);
	};

	class Grid3dContainer::TertiarySlice::PrimaryAisleSelector
	{
		friend Grid3dContainer::TertiarySlice;

		public:
			PrimaryAisleSelector(const PrimaryAisleSelector &) = delete;

			PrimaryAisle operator[](size_t s);
			TertiarySlice operator[](std::nullopt_t s);
		private:
			Grid3dContainer *mGridContainer;
			size_t mT;

			PrimaryAisleSelector(Grid3dContainer *gridContainer, size_t t);
	};
}

#include "Aisles.hpp"

namespace Kros::XrUi::Widgets::Containers
{
	inline Grid3dContainer::PrimarySlice::SecondaryAisleSelector::SecondaryAisleSelector(Grid3dContainer *gridContainer, size_t p) :
		mGridContainer(gridContainer), mP(p)
	{
	}

	inline Grid3dContainer::SecondaryAisle Grid3dContainer::PrimarySlice::SecondaryAisleSelector::operator [](size_t t)
	{
		return SecondaryAisle(mGridContainer, t, mP);
	}

	inline Grid3dContainer::PrimarySlice Grid3dContainer::PrimarySlice::SecondaryAisleSelector::operator [](std::nullopt_t t)
	{
		return PrimarySlice(mGridContainer, mP);
	}

	inline Grid3dContainer::SecondarySlice::TertiaryAisleSelector::TertiaryAisleSelector(Grid3dContainer *gridContainer, size_t s) :
		mGridContainer(gridContainer), mS(s)
	{
	}

	inline Grid3dContainer::TertiaryAisle Grid3dContainer::SecondarySlice::TertiaryAisleSelector::operator [](size_t p)
	{
		return TertiaryAisle(mGridContainer, p, mS);
	}

	inline Grid3dContainer::SecondarySlice Grid3dContainer::SecondarySlice::TertiaryAisleSelector::operator [](std::nullopt_t p)
	{
		return SecondarySlice(mGridContainer, mS);
	}

	inline Grid3dContainer::TertiarySlice::PrimaryAisleSelector::PrimaryAisleSelector(Grid3dContainer *gridContainer, size_t t) :
		mGridContainer(gridContainer), mT(t)
	{
	}

	inline Grid3dContainer::PrimaryAisle Grid3dContainer::TertiarySlice::PrimaryAisleSelector::operator [](size_t s)
	{
		return PrimaryAisle(mGridContainer, s, mT);
	}

	inline Grid3dContainer::TertiarySlice Grid3dContainer::TertiarySlice::PrimaryAisleSelector::operator [](std::nullopt_t s)
	{
		return TertiarySlice(mGridContainer, mT);
	}
}

#endif
