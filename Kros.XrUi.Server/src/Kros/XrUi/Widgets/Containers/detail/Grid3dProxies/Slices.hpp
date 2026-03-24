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

#ifndef Kros_XrUi_Widgets_Containers_detail_Grid3dProxies_Slices_hpp
#define Kros_XrUi_Widgets_Containers_detail_Grid3dProxies_Slices_hpp

#include "SliceSelectors.hpp"

namespace Kros::XrUi::Widgets::Containers
{
	class Grid3dContainer::PrimarySlice
	{
		friend Grid3dContainer::PrimarySliceSelector;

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
			Grid3dContainer *mGridContainer;
			size_t mP;

			PrimarySlice(Grid3dContainer *gridContainer, size_t p);
	};

	class Grid3dContainer::SecondarySlice
	{
		friend Grid3dContainer::SecondarySliceSelector;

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
			Grid3dContainer *mGridContainer;
			size_t mS;

			SecondarySlice(Grid3dContainer *gridContainer, size_t s);
	};

	class Grid3dContainer::TertiarySlice
	{
		friend Grid3dContainer::TertiarySliceSelector;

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
			Grid3dContainer *mGridContainer;
			size_t mT;

			TertiarySlice(Grid3dContainer *gridContainer, size_t s);
	};
}

#include "AisleSelectors.hpp"
#include "Aisles.hpp"

namespace Kros::XrUi::Widgets::Containers
{
	inline Grid3dContainer::PrimarySlice::PrimarySlice(Grid3dContainer *gridContainer, size_t p) :
		mGridContainer(gridContainer), mP(p)
	{
	}

	inline Grid3dContainer::TertiaryAisle Grid3dContainer::PrimarySlice::operator[](size_t s)
	{
		return TertiaryAisle(mGridContainer, mP, s);
	}

	inline Grid3dContainer::PrimarySlice::SecondaryAisleSelector Grid3dContainer::PrimarySlice::operator[](std::nullopt_t s)
	{
		return SecondaryAisleSelector(mGridContainer, mP);
	}

	inline void Grid3dContainer::PrimarySlice::InsertSecondaryAisle(size_t t)
	{
		InsertSecondaryAisle(t, {});
	}

	inline void Grid3dContainer::PrimarySlice::InsertTertiaryAisle(size_t s)
	{
		InsertTertiaryAisle(s, {});
	}

	inline Grid3dContainer::SecondarySlice::SecondarySlice(Grid3dContainer *gridContainer, size_t s) :
		mGridContainer(gridContainer), mS(s)
	{
	}

	inline Grid3dContainer::PrimaryAisle Grid3dContainer::SecondarySlice::operator[](size_t t)
	{
		return PrimaryAisle(mGridContainer, mS, t);
	}

	inline void Grid3dContainer::SecondarySlice::InsertPrimaryAisle(size_t t)
	{
		InsertPrimaryAisle(t, {});
	}

	inline void Grid3dContainer::SecondarySlice::InsertTertiaryAisle(size_t p)
	{
		InsertTertiaryAisle(p, {});
	}

	inline Grid3dContainer::SecondarySlice::TertiaryAisleSelector Grid3dContainer::SecondarySlice::operator[](std::nullopt_t t)
	{
		return TertiaryAisleSelector(mGridContainer, mS);
	}

	inline Grid3dContainer::TertiarySlice::TertiarySlice(Grid3dContainer *gridContainer, size_t t) :
		mGridContainer(gridContainer), mT(t)
	{
	}

	inline Grid3dContainer::SecondaryAisle Grid3dContainer::TertiarySlice::operator[](size_t p)
	{
		return SecondaryAisle(mGridContainer, mT, p);
	}

	inline Grid3dContainer::TertiarySlice::PrimaryAisleSelector Grid3dContainer::TertiarySlice::operator[](std::nullopt_t p)
	{
		return PrimaryAisleSelector(mGridContainer, mT);
	}

	inline void Grid3dContainer::TertiarySlice::InsertPrimaryAisle(size_t s)
	{
		InsertPrimaryAisle(s, {});
	}

	inline void Grid3dContainer::TertiarySlice::InsertSecondaryAisle(size_t p)
	{
		InsertSecondaryAisle(p, {});
	}
}

#endif
