#ifndef Unicorn_Xr_Widgets_Containers_GridSpaceContainer_hpp
#define Unicorn_Xr_Widgets_Containers_GridSpaceContainer_hpp

#include <unordered_map>
#include <vector>

#include "SpaceContainer.hpp"
#include "Unicorn/Xr/Flow/ContentLinearPosition.hpp"
#include "detail/GridContainer.hpp"

namespace Unicorn::Xr::Widgets::Containers
{
	namespace detail
	{
		extern template class GridContainer<SpaceContainer>;
	}

	// TODO: Rename to GridSpaceContainer

	/*!
		\brief A 3D spatial container where the Widgets are arranged in a grid.
	*/
	class GridSpace :
		public detail::GridContainer<SpaceContainer>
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

			GridSpace();
			GridSpace(const Utils::Text::utf8 &name);

			PrimarySliceSelector GetCells();

			template <typename W>
			W *AddWidget
			(
				W *widget,
				const Placement &placement,
				Flow::ContentAlignment alignment = Flow::ContentAlignment::Center
			);

			template <typename W>
			W *AddWidget
			(
				W *widget,
				const std::array<size_t, 3> &index, const std::array<size_t, 3> &span,
				Flow::ContentAlignment alignment = Flow::ContentAlignment::Center
			);

			template <typename W>
			const std::shared_ptr<W> &AddWidget
			(
				const std::shared_ptr<W> &widget,
				const Placement &placement,
				Flow::ContentAlignment alignment = Flow::ContentAlignment::Center
			);

			template <typename W>
			const std::shared_ptr<W> &AddWidget
			(
				const std::shared_ptr<W> &widget,
				const std::array<size_t, 3> &index, const std::array<size_t, 3> &span,
				Flow::ContentAlignment alignment = Flow::ContentAlignment::Center
			);

			template <typename W>
			void AddWidget
			(
				std::unique_ptr<W> &&widget,
				const Placement &placement,
				Flow::ContentAlignment alignment = Flow::ContentAlignment::Center
			);

			template <typename W>
			void AddWidget
			(
				std::unique_ptr<W> &&widget,
				const std::array<size_t, 3> &index, const std::array<size_t, 3> &span,
				Flow::ContentAlignment alignment = Flow::ContentAlignment::Center
			);
		private:
			void AddWidgetImpl
			(
				Widget *widget,
				const Placement &placement,
				Flow::ContentAlignment alignment
			);
	};

	template <typename W>
	inline W *GridSpace::AddWidget
	(
		W *widget,
		const Placement &placement,
		Flow::ContentAlignment alignment
	)
	{
		AddWidgetImpl(widget, placement, alignment);
		return widget;
	}

	template <typename W>
	inline W *GridSpace::AddWidget
	(
		W *widget,
		const std::array<size_t, 3> &index, const std::array<size_t, 3> &span,
		Flow::ContentAlignment alignment
	)
	{
		AddWidgetImpl(widget, Placement(index, span), alignment);
		return widget;
	}

	template <typename W>
	const std::shared_ptr<W> &GridSpace::AddWidget
	(
		const std::shared_ptr<W> &widget,
		const Placement &placement, Flow::ContentAlignment alignment
	)
	{
		AddWidgetImpl(widget.get(), placement, alignment);
		return AddChild(std::move(widget));
	}

	template <typename W>
	const std::shared_ptr<W> &GridSpace::AddWidget
	(
		const std::shared_ptr<W> &widget,
		const std::array<size_t, 3> &index, const std::array<size_t, 3> &span,
		Flow::ContentAlignment alignment
	)
	{
		AddWidgetImpl(widget.get(), Placement(index, span), alignment);
		return AddChild(std::move(widget));
	}

	template <typename W>
	void GridSpace::AddWidget
	(
		std::unique_ptr<W> &&widget, const Placement &placement, Flow::ContentAlignment alignment
	)
	{
		AddWidgetImpl(widget.get(), placement, alignment);
		AddChild(std::move(widget));
	}

	template <typename W>
	void GridSpace::AddWidget
	(
		std::unique_ptr<W> &&widget,
		const std::array<size_t, 3> &index, const std::array<size_t, 3> &span,
		Flow::ContentAlignment alignment
	)
	{
		AddWidgetImpl(widget.get(), Placement(index, span), alignment);
		AddChild(std::move(widget));
	}
}

#include "detail/GridSpaceProxies/SliceSelectors.hpp"
#include "detail/GridSpaceProxies/Slices.hpp"

namespace Unicorn::Xr::Widgets::Containers
{
	inline GridSpace::PrimarySliceSelector GridSpace::GetCells()
	{
		return PrimarySliceSelector(this);
	}
}

#endif
