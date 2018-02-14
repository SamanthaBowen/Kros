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

GridPanel::Cell::operator shared_ptr<Widget>()
{
	return mGridPanel->GridContainer::GetWidget({mP, mS, 0});
}

shared_ptr<Widget> GridPanel::Cell::operator =(const shared_ptr<Widget> &rhs)
{
	mGridPanel->GridContainer::AddWidget(rhs, {{mP, mS, 0}, {1, 1, 1}}, ContentAlignment::Center);
	return *this;
}

shared_ptr<Widget> GridPanel::Cell::operator =(shared_ptr<Widget> &&rhs)
{
	mGridPanel->GridContainer::AddWidget(move(rhs), {{mP, mS, 0}, {1, 1, 1}}, ContentAlignment::Center);
	return *this;
}
