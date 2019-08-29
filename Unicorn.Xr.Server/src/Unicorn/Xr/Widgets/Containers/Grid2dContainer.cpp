#include "Grid2dContainer.hpp"

using namespace std;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Containers::detail;

Grid2dContainer::Grid2dContainer() :
	Grid2dContainer("Grid 2D Container")
{
}

Grid2dContainer::Grid2dContainer(utf8 name) :
	GridContainer(move(name))
{
}

void Grid2dContainer::AddWidgetImpl(Widget *widget, const Placement &placement, Layout::Alignment alignment)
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

Grid2dContainer::PrimaryAisle Grid2dContainer::SecondaryAisleSelector::InsertPrimaryAisle(size_t s, const vector<shared_ptr<Widget>> &widgets)
{
	mGridContainer->GridContainer::InsertGap(Axis::Tertiary, 0, Axis::Secondary, s);

	size_t widgetsCount = widgets.size();
	for (size_t p = 0; p < widgetsCount; ++p)
		mGridContainer->AddWidget(widgets[p], {p, s}, Layout::Alignment::Center);

	return PrimaryAisle(mGridContainer, s);
}

Grid2dContainer::SecondaryAisle Grid2dContainer::SecondaryAisleSelector::InsertSecondaryAisle(size_t p, const vector<shared_ptr<Widget>> &widgets)
{
	mGridContainer->GridContainer::InsertGap(Axis::Tertiary, 0, Axis::Primary, p);

	size_t widgetsCount = widgets.size();
	for (size_t s = 0; s < widgetsCount; ++s)
		mGridContainer->AddWidget(widgets[s], {p, s}, Layout::Alignment::Center);

	return SecondaryAisle(mGridContainer, p);
}

void Grid2dContainer::SecondaryAisleSelector::RemovePrimaryAisle(size_t s)
{
	mGridContainer->GridContainer::RemoveAisle(Axis::Tertiary, 0, Axis::Secondary, s);
}

void Grid2dContainer::SecondaryAisleSelector::RemoveSecondaryAisle(size_t p)
{
	mGridContainer->GridContainer::RemoveAisle(Axis::Tertiary, 0, Axis::Primary, p);
}

Grid2dContainer::Cell::operator Widget*()
{
	return mGridContainer->GridContainer::GetWidget({mP, mS, 0});
}

Widget *Grid2dContainer::Cell::operator =(Widget *rhs)
{
	return mGridContainer->AddWidget(rhs, Grid2dContainer::Placement{ {mP, mS}, {1, 1} });
}

const shared_ptr<Widget> &Grid2dContainer::Cell::operator =(const shared_ptr<Widget> &rhs)
{
	return mGridContainer->AddWidget(rhs, Grid2dContainer::Placement{ {mP, mS}, {1, 1} });
}

void Grid2dContainer::Cell::Set(unique_ptr<Widget> &&rhs)
{
	mGridContainer->AddWidget(move(rhs), Grid2dContainer::Placement{ {mP, mS}, {1, 1} });
}
