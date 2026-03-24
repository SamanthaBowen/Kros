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

#include "Grid3dContainer.hpp"

using namespace std;

using namespace Kros::Utils::Text;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Containers;
using namespace Kros::XrUi::Widgets::Containers::detail;

Grid3dContainer::Grid3dContainer() :
	Grid3dContainer("Grid 3D Container")
{
}

Grid3dContainer::Grid3dContainer(utf8 name) :
	GridContainer(move(name))
{
}

void Grid3dContainer::AddWidgetImpl(Widget *widget, const Placement &placement, Layout::Alignment alignment)
{
	GridContainer::AddWidgetImpl
	(
		widget, GridContainer::Placement{placement.Index, placement.Span}, alignment
	);
}

void Grid3dContainer::PrimarySliceSelector::InsertPrimarySlice(size_t p)
{
	mGridContainer->GridContainer::InsertGap(Axis::Primary, p);
}

void Grid3dContainer::PrimarySliceSelector::InsertSecondarySlice(size_t s)
{
	mGridContainer->GridContainer::InsertGap(Axis::Secondary, s);
}

void Grid3dContainer::PrimarySliceSelector::InsertTertiarySlice(size_t t)
{
	mGridContainer->GridContainer::InsertGap(Axis::Tertiary, t);
}

void Grid3dContainer::PrimarySliceSelector::RemovePrimarySlice(size_t p)
{
	mGridContainer->GridContainer::RemoveSlice(Axis::Primary, p);
}

void Grid3dContainer::PrimarySliceSelector::RemoveSecondarySlice(size_t s)
{
	mGridContainer->GridContainer::RemoveSlice(Axis::Secondary, s);
}

void Grid3dContainer::PrimarySliceSelector::RemoveTertiarySlice(size_t t)
{
	mGridContainer->GridContainer::RemoveSlice(Axis::Tertiary, t);
}

// TODO: Refactor MarySlice::InsertNaryAisle.

void Grid3dContainer::PrimarySlice::InsertSecondaryAisle(size_t t, const vector<shared_ptr<Widget>> &widgets)
{
	mGridContainer->GridContainer::InsertGap(Axis::Primary, mP, Axis::Tertiary, t);

	size_t widgetsCount = widgets.size();
	for (size_t s = 0; s < widgetsCount; ++s)
		mGridContainer->AddWidget(widgets[s], {mP, s, t});
}

void Grid3dContainer::PrimarySlice::InsertTertiaryAisle(size_t s, const vector<shared_ptr<Widget>> &widgets)
{
	mGridContainer->GridContainer::InsertGap(Axis::Primary, mP, Axis::Secondary, s);

	size_t widgetsCount = widgets.size();
	for (size_t t = 0; t < widgetsCount; ++t)
		mGridContainer->AddWidget(widgets[t], {mP, s, t});
}

void Grid3dContainer::PrimarySlice::RemoveSecondaryAisle(size_t t)
{
	mGridContainer->GridContainer::RemoveAisle(Axis::Primary, mP, Axis::Tertiary, t);
}

void Grid3dContainer::PrimarySlice::RemoveTertiaryAisle(size_t s)
{
	mGridContainer->GridContainer::RemoveAisle(Axis::Primary, mP, Axis::Secondary, s);
}

void Grid3dContainer::SecondarySlice::InsertPrimaryAisle(size_t t, const vector<shared_ptr<Widget>> &widgets)
{
	mGridContainer->GridContainer::InsertGap(Axis::Secondary, mS, Axis::Tertiary, t);

	size_t widgetsCount = widgets.size();
	for (size_t p = 0; p < widgetsCount; ++p)
		mGridContainer->AddWidget(widgets[p], {p, mS, t});
}

void Grid3dContainer::SecondarySlice::InsertTertiaryAisle(size_t p, const vector<shared_ptr<Widget>> &widgets)
{
	mGridContainer->GridContainer::InsertGap(Axis::Secondary, mS, Axis::Primary, p);

	size_t widgetsCount = widgets.size();
	for (size_t t = 0; t < widgetsCount; ++t)
		mGridContainer->AddWidget(widgets[t], {p, mS, t});
}

void Grid3dContainer::SecondarySlice::RemovePrimaryAisle(size_t t)
{
	mGridContainer->GridContainer::RemoveAisle(Axis::Secondary, mS, Axis::Tertiary, t);
}

void Grid3dContainer::SecondarySlice::RemoveTertiaryAisle(size_t p)
{
	mGridContainer->GridContainer::RemoveAisle(Axis::Secondary, mS, Axis::Primary, p);
}

void Grid3dContainer::TertiarySlice::InsertPrimaryAisle(size_t s, const vector<shared_ptr<Widget>> &widgets)
{
	mGridContainer->GridContainer::InsertGap(Axis::Tertiary, mT, Axis::Secondary, s);

	size_t widgetsCount = widgets.size();
	for (size_t p = 0; p < widgetsCount; ++p)
		mGridContainer->AddWidget(widgets[p], {p, s, mT});
}

void Grid3dContainer::TertiarySlice::InsertSecondaryAisle(size_t p, const vector<shared_ptr<Widget>> &widgets)
{
	mGridContainer->GridContainer::InsertGap(Axis::Tertiary, mT, Axis::Primary, p);

	size_t widgetsCount = widgets.size();
	for (size_t s = 0; s < widgetsCount; ++s)
		mGridContainer->AddWidget(widgets[s], {p, s, mT});
}

void Grid3dContainer::TertiarySlice::RemovePrimaryAisle(size_t s)
{
	mGridContainer->GridContainer::RemoveAisle(Axis::Tertiary, mT, Axis::Secondary, s);
}

void Grid3dContainer::TertiarySlice::RemoveSecondaryAisle(size_t p)
{
	mGridContainer->GridContainer::RemoveAisle(Axis::Tertiary, mT, Axis::Primary, p);
}

Grid3dContainer::Cell::operator Widget*()
{
	return mGridContainer->GridContainer::GetWidget({mP, mS, mT});
}

Widget *Grid3dContainer::Cell::operator =(Widget *rhs)
{
	return mGridContainer->AddWidget(rhs, Grid3dContainer::Placement{ {mP, mS, mT}, {1, 1, 1} });
}

const shared_ptr<Widget> &Grid3dContainer::Cell::operator =(const shared_ptr<Widget> &rhs)
{
	return mGridContainer->AddWidget(rhs, Grid3dContainer::Placement{ {mP, mS, mT}, {1, 1, 1} });
}

void Grid3dContainer::Cell::Set(unique_ptr<Widget> &&rhs)
{
	mGridContainer->AddWidget(move(rhs), Grid3dContainer::Placement{ {mP, mS, mT}, {1, 1, 1} });
}
