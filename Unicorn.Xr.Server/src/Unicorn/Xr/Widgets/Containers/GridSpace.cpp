#include "GridSpace.hpp"

using namespace std;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Containers::detail;

GridSpace::GridSpace() :
	GridSpace("Grid Space")
{
}

GridSpace::GridSpace(const utf8 &name) :
	GridContainer<Space>(name)
{
}

void GridSpace::AddWidget(const shared_ptr<Widget> &widget, const Placement &placement, ContentAlignment alignment)
{
	GridContainer::AddWidget(widget, GridContainer::Placement{placement.Index, placement.Span}, alignment);
}

void GridSpace::AddWidget(const shared_ptr<Widget> &widget, const array<size_t, 3> &index, const array<size_t, 3> &span, ContentAlignment alignment)
{
	GridContainer::AddWidget(widget, GridContainer::Placement{index, span}, alignment);
}

void GridSpace::PrimarySliceSelector::InsertPrimarySlice(size_t p)
{
	mGridSpace->GridContainer::InsertGap(Axis::Primary, p);
}

void GridSpace::PrimarySliceSelector::InsertSecondarySlice(size_t s)
{
	mGridSpace->GridContainer::InsertGap(Axis::Secondary, s);
}

void GridSpace::PrimarySliceSelector::InsertTertiarySlice(size_t t)
{
	mGridSpace->GridContainer::InsertGap(Axis::Tertiary, t);
}

void GridSpace::PrimarySliceSelector::RemovePrimarySlice(size_t p)
{
	mGridSpace->GridContainer::RemoveSlice(Axis::Primary, p);
}

void GridSpace::PrimarySliceSelector::RemoveSecondarySlice(size_t s)
{
	mGridSpace->GridContainer::RemoveSlice(Axis::Secondary, s);
}

void GridSpace::PrimarySliceSelector::RemoveTertiarySlice(size_t t)
{
	mGridSpace->GridContainer::RemoveSlice(Axis::Tertiary, t);
}

// TODO: Refactor MarySlice::InsertNaryAisle.

void GridSpace::PrimarySlice::InsertSecondaryAisle(size_t t, const vector<shared_ptr<Widget>> &widgets)
{
	mGridSpace->GridContainer::InsertGap(Axis::Primary, mP, Axis::Tertiary, t);

	size_t widgetsCount = widgets.size();
	for (size_t s = 0; s < widgetsCount; ++s)
		mGridSpace->AddWidget(widgets[s], {mP, s, t}, ContentAlignment::Center);
}

void GridSpace::PrimarySlice::InsertTertiaryAisle(size_t s, const vector<shared_ptr<Widget>> &widgets)
{
	mGridSpace->GridContainer::InsertGap(Axis::Primary, mP, Axis::Secondary, s);

	size_t widgetsCount = widgets.size();
	for (size_t t = 0; t < widgetsCount; ++t)
		mGridSpace->AddWidget(widgets[t], {mP, s, t}, ContentAlignment::Center);
}

void GridSpace::PrimarySlice::RemoveSecondaryAisle(size_t t)
{
	mGridSpace->GridContainer::RemoveAisle(Axis::Primary, mP, Axis::Tertiary, t);
}

void GridSpace::PrimarySlice::RemoveTertiaryAisle(size_t s)
{
	mGridSpace->GridContainer::RemoveAisle(Axis::Primary, mP, Axis::Secondary, s);
}

void GridSpace::SecondarySlice::InsertPrimaryAisle(size_t t, const vector<shared_ptr<Widget>> &widgets)
{
	mGridSpace->GridContainer::InsertGap(Axis::Secondary, mS, Axis::Tertiary, t);

	size_t widgetsCount = widgets.size();
	for (size_t p = 0; p < widgetsCount; ++p)
		mGridSpace->AddWidget(widgets[p], {p, mS, t}, ContentAlignment::Center);
}

void GridSpace::SecondarySlice::InsertTertiaryAisle(size_t p, const vector<shared_ptr<Widget>> &widgets)
{
	mGridSpace->GridContainer::InsertGap(Axis::Secondary, mS, Axis::Primary, p);

	size_t widgetsCount = widgets.size();
	for (size_t t = 0; t < widgetsCount; ++t)
		mGridSpace->AddWidget(widgets[t], {p, mS, t}, ContentAlignment::Center);
}

void GridSpace::SecondarySlice::RemovePrimaryAisle(size_t t)
{
	mGridSpace->GridContainer::RemoveAisle(Axis::Secondary, mS, Axis::Tertiary, t);
}

void GridSpace::SecondarySlice::RemoveTertiaryAisle(size_t p)
{
	mGridSpace->GridContainer::RemoveAisle(Axis::Secondary, mS, Axis::Primary, p);
}

void GridSpace::TertiarySlice::InsertPrimaryAisle(size_t s, const vector<shared_ptr<Widget>> &widgets)
{
	mGridSpace->GridContainer::InsertGap(Axis::Tertiary, mT, Axis::Secondary, s);

	size_t widgetsCount = widgets.size();
	for (size_t p = 0; p < widgetsCount; ++p)
		mGridSpace->AddWidget(widgets[p], {p, s, mT}, ContentAlignment::Center);
}

void GridSpace::TertiarySlice::InsertSecondaryAisle(size_t p, const vector<shared_ptr<Widget>> &widgets)
{
	mGridSpace->GridContainer::InsertGap(Axis::Tertiary, mT, Axis::Primary, p);

	size_t widgetsCount = widgets.size();
	for (size_t s = 0; s < widgetsCount; ++s)
		mGridSpace->AddWidget(widgets[s], {p, s, mT}, ContentAlignment::Center);
}

void GridSpace::TertiarySlice::RemovePrimaryAisle(size_t s)
{
	mGridSpace->GridContainer::RemoveAisle(Axis::Tertiary, mT, Axis::Secondary, s);
}

void GridSpace::TertiarySlice::RemoveSecondaryAisle(size_t p)
{
	mGridSpace->GridContainer::RemoveAisle(Axis::Tertiary, mT, Axis::Primary, p);
}

GridSpace::Cell::operator shared_ptr<Widget>()
{
	return mGridSpace->GridContainer::GetWidget({mP, mS, mT});
}

shared_ptr<Widget> GridSpace::Cell::operator =(const shared_ptr<Widget> &rhs)
{
	mGridSpace->GridContainer::AddWidget(rhs, {{mP, mS, mT}, {1, 1, 1}}, ContentAlignment::Center);
	return *this;
}

shared_ptr<Widget> GridSpace::Cell::operator =(shared_ptr<Widget> &&rhs)
{
	mGridSpace->GridContainer::AddWidget(move(rhs), {{mP, mS, mT}, {1, 1, 1}}, ContentAlignment::Center);
	return *this;
}
