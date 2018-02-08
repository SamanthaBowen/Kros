#include "GridPanel.hpp"

using namespace std;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Containers::detail;

GridPanel::GridPanel() :
	GridPanel("Grid Panel")
{
}

GridPanel::GridPanel(const utf8 &name) :
	GridContainer<Panel>(name)
{
}

void GridPanel::AddWidget(const shared_ptr<Widget> &widget, const Placement &placement, ContentAlignment alignment)
{
	GridContainer::AddWidget
	(
		widget,
		GridContainer::Placement
		{
			{ placement.Index[0], placement.Index[1], 0 },
			{ placement.Span[0], placement.Span[1], 1 }
		},
		alignment
	);
}

void GridPanel::AddWidget(const shared_ptr<Widget> &widget, const array<size_t, 2> &index, const array<size_t, 2> &span, ContentAlignment alignment)
{
	GridContainer::AddWidget
	(
		widget,
		GridContainer::Placement
		{
			{ index[0], index[1], 0 },
			{ span[0], span[1], 1 }
		},
		alignment
	);
}
