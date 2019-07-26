#include "GridPanel.hpp"

using namespace std;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Widgets;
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

void GridPanel::AddWidgetImpl(Widget *widget, const Placement &placement, ContentAlignment alignment)
{
	GridContainer::AddWidgetImpl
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

// TODO: Refactor MaryAisleSelector::InsertNaryAisle.

GridPanel::PrimaryAisle GridPanel::SecondaryAisleSelector::InsertPrimaryAisle(size_t s, const vector<shared_ptr<Widget>> &widgets)
{
	mGridPanel->GridContainer::InsertGap(Axis::Tertiary, 0, Axis::Secondary, s);

	size_t widgetsCount = widgets.size();
	for (size_t p = 0; p < widgetsCount; ++p)
		mGridPanel->AddWidget(widgets[p], {p, s}, ContentAlignment::Center);

	return PrimaryAisle(mGridPanel, s);
}

GridPanel::SecondaryAisle GridPanel::SecondaryAisleSelector::InsertSecondaryAisle(size_t p, const vector<shared_ptr<Widget>> &widgets)
{
	mGridPanel->GridContainer::InsertGap(Axis::Tertiary, 0, Axis::Primary, p);

	size_t widgetsCount = widgets.size();
	for (size_t s = 0; s < widgetsCount; ++s)
		mGridPanel->AddWidget(widgets[s], {p, s}, ContentAlignment::Center);

	return SecondaryAisle(mGridPanel, p);
}

void GridPanel::SecondaryAisleSelector::RemovePrimaryAisle(size_t s)
{
	mGridPanel->GridContainer::RemoveAisle(Axis::Tertiary, 0, Axis::Secondary, s);
}

void GridPanel::SecondaryAisleSelector::RemoveSecondaryAisle(size_t p)
{
	mGridPanel->GridContainer::RemoveAisle(Axis::Tertiary, 0, Axis::Primary, p);
}

GridPanel::Cell::operator Widget*()
{
	return mGridPanel->GridContainer::GetWidget({mP, mS, 0});
}

Widget *GridPanel::Cell::operator =(Widget *rhs)
{
	return mGridPanel->AddWidget(rhs, GridPanel::Placement{ {mP, mS}, {1, 1} });
}

const shared_ptr<Widget> &GridPanel::Cell::operator =(const shared_ptr<Widget> &rhs)
{
	return mGridPanel->AddWidget(rhs, GridPanel::Placement{ {mP, mS}, {1, 1} });
}

void GridPanel::Cell::Set(unique_ptr<Widget> &&rhs)
{
	mGridPanel->AddWidget(move(rhs), GridPanel::Placement{ {mP, mS}, {1, 1} });
}
