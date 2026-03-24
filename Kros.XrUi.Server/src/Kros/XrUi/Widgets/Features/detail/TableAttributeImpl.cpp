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

#include "TableAttributeImpl.hpp"

#include "TableEntryImpl.hpp"
#include "TableHeaderImpl.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Kros::Utils::Text;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Features::detail;

TableAttributeImpl::TableAttributeImpl(utf8 attributeName) :
	Widget(move(attributeName)),
	mTable(nullptr),
	mHeader(nullptr)
{
	AddChild(&mHeaderContainer);
	mHeaderContainer.AddSizeConstraintsChangedHandler(bind(&TableAttributeImpl::HandleHeaderContainerSizeConstraints, this));
}

TableAttributeImpl::~TableAttributeImpl()
{
}

Widget* TableAttributeImpl::GetHeader()
{
	return mHeader;
}

void TableAttributeImpl::SetHeaderImpl(Widget* header)
{
	if (mHeader != header)
	{
		if (mHeader)
			mHeaderContainer.RemoveWidget(mHeader);

		mHeader = header;

		if (header)
			mHeaderContainer.AddWidget(header);
	}
}

void TableAttributeImpl::SetHeaderImpl(std::shared_ptr<Widget> header)
{
	if (mHeader != header.get())
	{
		if (mHeader)
			mHeaderContainer.RemoveWidget(mHeader);

		mHeader = header.get();

		if (header)
			mHeaderContainer.AddWidget(move(header));
	}
}

void TableAttributeImpl::SetHeaderImpl(std::unique_ptr<Widget> header)
{
	if (mHeader != header.get())
	{
		if (mHeader)
			mHeaderContainer.RemoveWidget(mHeader);

		mHeader = header.get();

		if (header)
			mHeaderContainer.AddWidget(move(header));
	}
}

void TableAttributeImpl::UpdateSizeConstraints(size_t index)
{
	const auto flow = mTable->GetEffectiveFlow();
	const auto axisAlong = flow.GetSecondaryAxis();
	const auto axisAcross = flow.GetPrimaryAxis();

	SizeConstraints sizeConstraints;

	if (mHeaderContainer.GetSpecifiedIsPresented())
	{
		const auto cellSizeConstraints = mHeaderContainer.GetSizeConstraints();
		axisAlong(sizeConstraints.Minimum) = axisAlong(sizeConstraints.Minimum) + axisAlong(cellSizeConstraints.Minimum);
		axisAlong(sizeConstraints.Maximum) = axisAlong(sizeConstraints.Maximum) + axisAlong(cellSizeConstraints.Maximum);
		axisAlong(sizeConstraints.Preferred) = axisAlong(sizeConstraints.Preferred) + axisAlong(cellSizeConstraints.Preferred);

		axisAcross(sizeConstraints.Minimum) = max<Length>(axisAcross(sizeConstraints.Minimum), axisAcross(cellSizeConstraints.Minimum));
		axisAcross(sizeConstraints.Maximum) = max<Length>(axisAcross(sizeConstraints.Maximum), axisAcross(cellSizeConstraints.Maximum));
		axisAcross(sizeConstraints.Preferred) = max<Length>(axisAcross(sizeConstraints.Preferred), axisAcross(cellSizeConstraints.Preferred));

		Z(sizeConstraints.Minimum) = max<Length>(Z(sizeConstraints.Minimum), Z(cellSizeConstraints.Minimum));
		Z(sizeConstraints.Maximum) = max<Length>(Z(sizeConstraints.Maximum), Z(cellSizeConstraints.Maximum));
		Z(sizeConstraints.Preferred) = max<Length>(Z(sizeConstraints.Preferred), Z(cellSizeConstraints.Preferred));
	}

	const auto getEntryImpl = mTable->mGetEntryImpl;

	for (const auto& entry : mTable->mEntries)
	{
		if (const auto cell = getEntryImpl(entry)->GetCell(index))
		{
			const auto cellSizeConstraints = cell->GetSizeConstraints();

			axisAlong(sizeConstraints.Minimum) = axisAlong(sizeConstraints.Minimum) + axisAlong(cellSizeConstraints.Minimum);
			axisAlong(sizeConstraints.Maximum) = axisAlong(sizeConstraints.Maximum) + axisAlong(cellSizeConstraints.Maximum);
			axisAlong(sizeConstraints.Preferred) = axisAlong(sizeConstraints.Preferred) + axisAlong(cellSizeConstraints.Preferred);

			axisAcross(sizeConstraints.Minimum) = max<Length>(axisAcross(sizeConstraints.Minimum), axisAcross(cellSizeConstraints.Minimum));
			axisAcross(sizeConstraints.Maximum) = max<Length>(axisAcross(sizeConstraints.Maximum), axisAcross(cellSizeConstraints.Maximum));
			axisAcross(sizeConstraints.Preferred) = max<Length>(axisAcross(sizeConstraints.Preferred), axisAcross(cellSizeConstraints.Preferred));

			Z(sizeConstraints.Minimum) = max<Length>(Z(sizeConstraints.Minimum), Z(cellSizeConstraints.Minimum));
			Z(sizeConstraints.Maximum) = max<Length>(Z(sizeConstraints.Maximum), Z(cellSizeConstraints.Maximum));
			Z(sizeConstraints.Preferred) = max<Length>(Z(sizeConstraints.Preferred), Z(cellSizeConstraints.Preferred));
		}
	}

	SetSizeConstraints(sizeConstraints);
}

void TableAttributeImpl::UpdateHeaderCellPresentation()
{
	const auto header = mTable->mHeader.get();

	if (header->GetEffectiveIsPresented())
	{
		mHeaderContainer.SetSpecifiedIsPresented(true);

		const auto flow = mTable->GetEffectiveFlow();
		const auto axisP = flow.GetPrimaryAxis();
		const auto axisS = flow.GetSecondaryAxis();

		vec<Length, 3> cellPosition;

		axisP(cellPosition) = Length::from_value(0);
		axisS(cellPosition) = axisS(header->GetPosition());
		Z(cellPosition) = Length::from_value(0);

		mHeaderContainer.SetPose(cellPosition);

		vec<Length, 3> cellArrangementSize;
		const auto headerSize = header->GetSize();

		axisP(cellArrangementSize) = axisP(GetSize());
		axisS(cellArrangementSize) = axisS(headerSize);
		Z(cellArrangementSize) = Z(headerSize);

		SetArrangementSize(&mHeaderContainer, cellArrangementSize);
	}
	else
		mHeaderContainer.SetSpecifiedIsPresented(false);
}

void TableAttributeImpl::HandleHeaderContainerSizeConstraints()
{
	mTable->mHeader->UpdateSizeConstraints();
	UpdateSizeConstraints(mTable->GetAttributeIndex(this));
}
