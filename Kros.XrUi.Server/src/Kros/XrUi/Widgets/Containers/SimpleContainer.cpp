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

#include "SimpleContainer.hpp"

using namespace std;
using namespace std::placeholders;
using namespace Kros::Utils::Text;
using namespace Kros::XrUi;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Containers;

SimpleContainer::SimpleContainer(utf8 name) :
	Container(move(name)),
	mLayoutConstraintsFreezes(0),
	mLayoutSizesFreezes(0),
	mLayoutPlacementsFreezes(0),
	mLayoutTotalConstraintsValid(true),
	mLayoutSizesValid(true),
	mLayoutPlacementsValid(true),
	mIsPresentedEffectiveChangedConnection(AddEffectiveIsPresentedChangedHandler(bind(&SimpleContainer::HandleEffectiveIsPresentedChanged, this, _1)))
{
}

void SimpleContainer::InvalidateLayoutWidgetConstraints(const Widget *widget)
{
	UpdateLayoutWidgetConstraints(widget);
	InvalidateLayoutTotalConstraints();
}

void SimpleContainer::InvalidateLayoutTotalConstraints()
{
	if (mLayoutTotalConstraintsValid)
	{
		mLayoutTotalConstraintsValid = false;
		mLayoutSizesValid = false;
		mLayoutPlacementsValid = false;

		if (GetEffectiveIsPresented() and (mLayoutConstraintsFreezes <= 0))
		{
			mLayoutTotalConstraintsValid = true;
			UpdateLayoutTotalConstraints();

			if (mLayoutSizesFreezes <= 0)
			{
				mLayoutSizesValid = true;
				UpdateLayoutSizes();

				if (mLayoutPlacementsFreezes <= 0)
				{
					mLayoutPlacementsValid = true;
					UpdateLayoutPlacements();
				}
			}
		}
	}
}

void SimpleContainer::InvalidateLayoutSizes()
{
	if (mLayoutSizesValid)
	{
		mLayoutSizesValid = false;
		mLayoutPlacementsValid = false;

		if (GetEffectiveIsPresented() and (mLayoutSizesFreezes <= 0))
		{
			mLayoutSizesValid = true;
			UpdateLayoutSizes();

			if (mLayoutPlacementsFreezes <= 0)
			{
				mLayoutPlacementsValid = true;
				UpdateLayoutPlacements();
			}
		}
	}
}

void SimpleContainer::InvalidateLayoutPlacements()
{
	if (mLayoutPlacementsValid)
	{
		mLayoutPlacementsValid = false;

		if (GetEffectiveIsPresented() and (mLayoutPlacementsFreezes <= 0))
		{
			mLayoutPlacementsValid = true;
			UpdateLayoutPlacements();
		}
	}
}

void SimpleContainer::FreezeLayoutConstraintsImpl()
{
	++mLayoutConstraintsFreezes;
}

void SimpleContainer::FreezeLayoutSizesImpl()
{
	++mLayoutSizesFreezes;
}

void SimpleContainer::FreezeLayoutPlacementsImpl()
{
	++mLayoutPlacementsFreezes;
}

void SimpleContainer::ThawLayoutConstraintsImpl()
{
	if (--mLayoutConstraintsFreezes <= 0)
	{
		mLayoutConstraintsFreezes = 0;

		if (GetEffectiveIsPresented())
		{
			if (!mLayoutTotalConstraintsValid)
			{
				mLayoutTotalConstraintsValid = true;
				UpdateLayoutTotalConstraints();
			}

			if (!mLayoutSizesValid and (mLayoutSizesFreezes <= 0))
			{
				mLayoutSizesValid = true;
				UpdateLayoutSizes();
			}

			if (!mLayoutPlacementsValid and (mLayoutPlacementsFreezes <= 0))
			{
				mLayoutPlacementsValid = true;
				UpdateLayoutPlacements();
			}
		}
	}
}

void SimpleContainer::ThawLayoutSizesImpl()
{
	if (--mLayoutSizesFreezes <= 0)
	{
		mLayoutSizesFreezes = 0;

		if (GetEffectiveIsPresented())
		{
			if (!mLayoutSizesValid)
			{
				mLayoutSizesValid = true;
				UpdateLayoutSizes();
			}

			if (!mLayoutPlacementsValid and (mLayoutPlacementsFreezes <= 0))
			{
				mLayoutPlacementsValid = true;
				UpdateLayoutPlacements();
			}
		}
	}
}

void SimpleContainer::ThawLayoutPlacementsImpl()
{
	if (--mLayoutPlacementsFreezes <= 0)
	{
		mLayoutPlacementsFreezes = 0;

		if (GetEffectiveIsPresented())
		{
			if (!mLayoutPlacementsValid)
			{
				mLayoutPlacementsValid = true;
				UpdateLayoutPlacements();
			}
		}
	}
}

void SimpleContainer::HandleEffectiveIsPresentedChanged(bool newEffectiveIsPresented)
{
	if (newEffectiveIsPresented)
	{
		if (!mLayoutTotalConstraintsValid and (mLayoutConstraintsFreezes <= 0))
		{
			mLayoutTotalConstraintsValid = true;
			UpdateLayoutTotalConstraints();
		}

		if (!mLayoutSizesValid and (mLayoutSizesFreezes <= 0))
		{
			mLayoutSizesValid = true;
			UpdateLayoutSizes();
		}

		if (!mLayoutPlacementsValid and (mLayoutPlacementsFreezes <= 0))
		{
			mLayoutPlacementsValid = true;
			UpdateLayoutPlacements();
		}
	}
}

void SimpleContainer::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	InvalidateLayoutSizes();
}

void SimpleContainer::HandleArrangementSizeConstraintsChanged(Widget *widget, const SizeConstraints &oldSizeConstraints, const SizeConstraints &newSizeConstraints)
{
	InvalidateLayoutWidgetConstraints(widget);
}

void SimpleContainer::HandleArrangementSemiresolvedSizeChanged
(
	Widget *widget, const SizeSemiresolved& oldSemiresolvedSize, const SizeSemiresolved& newSemiresolvedSize
)
{
	InvalidateLayoutWidgetConstraints(widget);
}
