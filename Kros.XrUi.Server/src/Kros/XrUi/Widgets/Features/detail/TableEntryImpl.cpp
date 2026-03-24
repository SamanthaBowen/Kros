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

#include "TableEntryImpl.hpp"

#include "TableAttributeImpl.hpp"

using namespace std;
using namespace boost::qvm;
using namespace boost::signals2;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Features::detail;

struct TableEntryImpl::CellInfo
{
	unique_ptr<Widget> Widget;
	scoped_connection SemiresolvedArrangementSizeChangedConnection;
	scoped_connection SizeConstraintsChangedConnection;
};

TableEntryImpl::TableEntryImpl() :
	mTable(nullptr)
{
}

TableEntryImpl::~TableEntryImpl()
{
}

Widget* TableEntryImpl::GetCell(size_t index)
{
	return mCells[index].Widget.get();
}

void TableEntryImpl::SetCell(size_t index, unique_ptr<Widget> widget)
{
	auto& cell = mCells[index];

	if (cell.Widget)
	{
		cell.SizeConstraintsChangedConnection.disconnect();
		const auto oldWidget = exchange(cell.Widget, nullptr);
		RemoveChild(oldWidget);
	}
	
	cell.Widget = move(widget);

	if (cell.Widget)
	{
		AddChildUnowned(cell.Widget);
		UpdateCellPose(index);

		cell.SemiresolvedArrangementSizeChangedConnection =
			cell.Widget->AddSemiresolvedArrangementSizeChangedHandler
			(
				bind(&TableEntryImpl::HandleCellSemiresolvedArrangmentSizeChanged, this, cell.Widget.get())
			);

		cell.SizeConstraintsChangedConnection =
			cell.Widget->AddSizeConstraintsChangedHandler
			(
				bind(&TableEntryImpl::HandleCellSizeConstraintsChanged, this, cell.Widget.get())
			);
	}
}

void TableEntryImpl::AddCell(size_t index)
{
	mCells.emplace(mCells.begin() + index);
}

void TableEntryImpl::RemoveCell(size_t index)
{
	mCells.erase(mCells.begin() + index);
}

void TableEntryImpl::UpdateCellPose(size_t index)
{
	const auto flow = mTable->GetEffectiveFlow();
	const auto axisP = flow.GetPrimaryAxis();
	const auto axisS = flow.GetSecondaryAxis();

	if (const auto& cellWidget = mCells[index].Widget)
	{
		const auto attribute = mTable->GetAttribute(index);
		vec<Length, 3> cellPosition;

		axisP(cellPosition) = axisP(attribute->GetPosition());
		axisS(cellPosition) = Length::from_value(0);
		Z(cellPosition) = Length::from_value(0);

		cellWidget->SetPose(cellPosition);
	}
}

void TableEntryImpl::UpdateCellSize(size_t index)
{
	const auto flow = mTable->GetEffectiveFlow();
	const auto axisP = flow.GetPrimaryAxis();
	const auto axisS = flow.GetSecondaryAxis();

	if (const auto& cellWidget = mCells[index].Widget)
	{
		auto maxCellSize = GetSize();

		axisP(maxCellSize) = axisP(mTable->GetAttribute(index)->GetSize());
		SetArrangementSize(cellWidget.get(), cellWidget->GetSemiresolvedArrangementSize().Resolve(maxCellSize));
	}
}

void TableEntryImpl::HandleCellSemiresolvedArrangmentSizeChanged(Widget* cell)
{
	const auto iter = find_if(mCells.begin(), mCells.end(), [cell](const auto& cellInfo) { return cellInfo.Widget.get() == cell; });
	const auto index = distance(mCells.begin(), iter);

	UpdateCellSize(index);
}

void TableEntryImpl::HandleCellSizeConstraintsChanged(Widget* cell)
{
	const auto iter = find_if(mCells.begin(), mCells.end(), [cell](const auto& cellInfo) { return cellInfo.Widget.get() == cell; });
	const auto index = distance(mCells.begin(), iter);

	mTable->GetAttribute(index)->UpdateSizeConstraints(index);
	UpdateSizeConstraints();
}

void TableEntryImpl::UpdateSizeConstraints()
{
	const auto flow = mTable->GetEffectiveFlow();
	const auto axisP = flow.GetPrimaryAxis();
	const auto axisS = flow.GetSecondaryAxis();

	SizeConstraints sizeConstraints;

	for (const auto& cell : mCells)
	{
		if (const auto& cellWidget = cell.Widget)
		{
			const auto cellWidgetSizeConstraints = cellWidget->GetSizeConstraints();

			axisP(sizeConstraints.Minimum) += axisP(cellWidgetSizeConstraints.Minimum);
			axisS(sizeConstraints.Minimum) = max(axisS(sizeConstraints.Minimum), axisS(cellWidgetSizeConstraints.Minimum));
			Z(sizeConstraints.Minimum) = max(Z(sizeConstraints.Minimum), Z(cellWidgetSizeConstraints.Minimum));

			axisP(sizeConstraints.Maximum) += axisP(cellWidgetSizeConstraints.Maximum);
			axisS(sizeConstraints.Maximum) = max(axisS(sizeConstraints.Maximum), axisS(cellWidgetSizeConstraints.Maximum));
			Z(sizeConstraints.Maximum) = max(Z(sizeConstraints.Maximum), Z(cellWidgetSizeConstraints.Maximum));

			axisP(sizeConstraints.Preferred) += axisP(cellWidgetSizeConstraints.Preferred);
			axisS(sizeConstraints.Preferred) = max(axisS(sizeConstraints.Preferred), axisS(cellWidgetSizeConstraints.Preferred));
			Z(sizeConstraints.Preferred) = max(Z(sizeConstraints.Preferred), Z(cellWidgetSizeConstraints.Preferred));
		}
	}

	SetSizeConstraints(sizeConstraints);
}
