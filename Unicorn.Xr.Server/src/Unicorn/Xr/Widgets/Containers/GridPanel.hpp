#ifndef Unicorn_Xr_Widgets_Containers_GridPanel_hpp
#define Unicorn_Xr_Widgets_Containers_GridPanel_hpp

#include <unordered_map>
#include <vector>

#include "Panel.hpp"
#include "Unicorn/Xr/Flow/ContentLinearPosition.hpp"
#include "detail/GridContainer.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Containers
{
	namespace detail
	{
		extern template class GridContainer<Panel>;
	}

	/*!
		\brief A roughly-flat planar container where the Widgets are arranged in a grid.
	*/
	class GridPanel :
		public detail::GridContainer<Panel>
	{
		public:
			struct Placement
			{
				std::array<size_t, 2> Index;
				std::array<size_t, 2> Span;

				constexpr inline Placement(const std::array<size_t, 2> &index, const std::array<size_t, 2> &span) :
					Index(index),
					Span(span)
				{
				}

				constexpr inline Placement(const std::array<size_t, 2> &index) :
					Placement(index, {1, 1})
				{
				}

				constexpr inline Placement(size_t indexPrimary, size_t indexSecondary) :
					Placement({indexPrimary, indexSecondary}, {1, 1})
				{
				}
			};

			class SecondaryAisleSelector;
			class PrimaryAisleSelector;
			class PrimaryAisle;
			class SecondaryAisle;
			class Cell;

			GridPanel();
			GridPanel(const Utils::Text::utf8 &name);

			SecondaryAisleSelector GetCells();

			void AddWidget
			(
				const std::shared_ptr<Widget> &widget,
				const Placement &placement,
				Flow::ContentAlignment alignment = Flow::ContentAlignment::Center
			);

			void AddWidget
			(
				const std::shared_ptr<Widget> &widget,
				const std::array<size_t, 2> &index, const std::array<size_t, 2> &span,
				Flow::ContentAlignment alignment = Flow::ContentAlignment::Center
			);
	};
}
}
}
}

#include "detail/GridPanelProxies/AisleSelectors.hpp"
#include "detail/GridPanelProxies/Aisles.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Containers
{
	inline GridPanel::SecondaryAisleSelector GridPanel::GetCells()
	{
		return SecondaryAisleSelector(this);
	}
}
}
}
}

#endif
