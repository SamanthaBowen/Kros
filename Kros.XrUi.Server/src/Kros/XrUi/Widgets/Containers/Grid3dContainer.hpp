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

#ifndef Kros_XrUi_Widgets_Containers_Grid3dContainer_hpp
#define Kros_XrUi_Widgets_Containers_Grid3dContainer_hpp

#include <unordered_map>
#include <vector>

#include "Kros/XrUi/Layout/Alignment.hpp"
#include "detail/GridContainer.hpp"

namespace Kros::XrUi::Widgets::Containers
{
	namespace detail
	{
		class GridContainer;
	}

	//! \brief A 3D spatial container where the Widgets are arranged in a grid.
	class Grid3dContainer :
		public detail::GridContainer
	{
		public:
			struct Placement
			{
				std::array<size_t, 3> Index;
				std::array<size_t, 3> Span;

				constexpr inline Placement(const std::array<size_t, 3> &index, const std::array<size_t, 3> &span) :
					Index(index),
					Span(span)
				{
				}

				constexpr inline Placement(const std::array<size_t, 3> &index) :
					Placement(index, {1, 1, 1})
				{
				}

				constexpr inline Placement(size_t indexPrimary, size_t indexSecondary, size_t indexTertiary) :
					Placement({indexPrimary, indexSecondary, indexTertiary}, {1, 1, 1})
				{
				}
			};

			class PrimarySliceSelector;
			class SecondarySliceSelector;
			class TertiarySliceSelector;
			class PrimarySlice;
			class SecondarySlice;
			class TertiarySlice;
			class PrimaryAisle;
			class SecondaryAisle;
			class TertiaryAisle;
			class Cell;

			Grid3dContainer();
			Grid3dContainer(Utils::Text::utf8 name);

			PrimarySliceSelector GetCells();

			/*!
				\brief Add a widget to this container

				Like the raw pointer overload of AddChild, this overload does not take ownership of widget.
			*/
			template <typename W>
			W *AddWidget
			(
				W *widget,
				const Placement &placement,
				Layout::Alignment alignment = Layout::Alignment::CenterBack
			);

			/*!
				\brief Add a widget to this container

				Like the raw pointer overload of AddChild, this overload does not take ownership of widget.
			*/
			template <typename W>
			W *AddWidget
			(
				W *widget,
				const std::array<size_t, 3> &index, const std::array<size_t, 3> &span,
				Layout::Alignment alignment = Layout::Alignment::CenterBack
			);

			/*!
				\brief Add a widget to this container.

				Like the shared pointer overload of AddChild, this overload takes shared ownership of widget.
			*/
			template <typename W>
			const std::shared_ptr<W> &AddWidget
			(
				const std::shared_ptr<W> &widget,
				const Placement &placement,
				Layout::Alignment alignment = Layout::Alignment::CenterBack
			);

			/*!
				\brief Add a widget to this container.

				Like the shared pointer overload of AddChild, this overload takes shared ownership of widget.
			*/
			template <typename W>
			const std::shared_ptr<W> &AddWidget
			(
				const std::shared_ptr<W> &widget,
				const std::array<size_t, 3> &index, const std::array<size_t, 3> &span,
				Layout::Alignment alignment = Layout::Alignment::CenterBack
			);

			/*!
				\brief Add a widget to this container.

				Like the unique pointer overload of AddChild, this overload takes exclusive ownership of widget.
			*/
			template <typename W>
			void AddWidget
			(
				std::unique_ptr<W> &&widget,
				const Placement &placement,
				Layout::Alignment alignment = Layout::Alignment::CenterBack
			);

			/*!
				\brief Add a widget to this container.

				Like the unique pointer overload of AddChild, this overload takes exclusive ownership of widget.
			*/
			template <typename W>
			void AddWidget
			(
				std::unique_ptr<W> &&widget,
				const std::array<size_t, 3> &index, const std::array<size_t, 3> &span,
				Layout::Alignment alignment = Layout::Alignment::CenterBack
			);
		private:
			void AddWidgetImpl
			(
				Widget *widget,
				const Placement &placement,
				Layout::Alignment alignment
			);
	};

	template <typename W>
	inline W *Grid3dContainer::AddWidget
	(
		W *widget,
		const Placement &placement,
		Layout::Alignment alignment
	)
	{
		AddWidgetImpl(widget, placement, alignment);
		return widget;
	}

	template <typename W>
	inline W *Grid3dContainer::AddWidget
	(
		W *widget,
		const std::array<size_t, 3> &index, const std::array<size_t, 3> &span,
		Layout::Alignment alignment
	)
	{
		AddWidgetImpl(widget, Placement(index, span), alignment);
		return widget;
	}

	template <typename W>
	const std::shared_ptr<W> &Grid3dContainer::AddWidget
	(
		const std::shared_ptr<W> &widget,
		const Placement &placement, Layout::Alignment alignment
	)
	{
		AddWidgetImpl(widget.get(), placement, alignment);
		return AddChild(std::move(widget));
	}

	template <typename W>
	const std::shared_ptr<W> &Grid3dContainer::AddWidget
	(
		const std::shared_ptr<W> &widget,
		const std::array<size_t, 3> &index, const std::array<size_t, 3> &span,
		Layout::Alignment alignment
	)
	{
		AddWidgetImpl(widget.get(), Placement(index, span), alignment);
		return AddChild(std::move(widget));
	}

	template <typename W>
	void Grid3dContainer::AddWidget
	(
		std::unique_ptr<W> &&widget, const Placement &placement, Layout::Alignment alignment
	)
	{
		AddWidgetImpl(widget.get(), placement, alignment);
		AddChild(std::move(widget));
	}

	template <typename W>
	void Grid3dContainer::AddWidget
	(
		std::unique_ptr<W> &&widget,
		const std::array<size_t, 3> &index, const std::array<size_t, 3> &span,
		Layout::Alignment alignment
	)
	{
		AddWidgetImpl(widget.get(), Placement(index, span), alignment);
		AddChild(std::move(widget));
	}
}

#include "detail/Grid3dProxies/SliceSelectors.hpp"
#include "detail/Grid3dProxies/Slices.hpp"

namespace Kros::XrUi::Widgets::Containers
{
	inline Grid3dContainer::PrimarySliceSelector Grid3dContainer::GetCells()
	{
		return PrimarySliceSelector(this);
	}
}

#endif
