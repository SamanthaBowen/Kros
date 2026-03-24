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

#include "TableHeaderImpl.hpp"

#include "TableAttributeImpl.hpp"

using namespace std;
using namespace boost::qvm;
using namespace boost::signals2;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Features::detail;

TableHeaderImpl::TableHeaderImpl() :
	mTable(nullptr)
{
}

TableHeaderImpl::~TableHeaderImpl()
{
}

void TableHeaderImpl::UpdateSizeConstraints()
{
	const auto flow = mTable->GetEffectiveFlow();
	const auto axisP = flow.GetPrimaryAxis();
	const auto axisS = flow.GetSecondaryAxis();

	SizeConstraints sizeConstraints;

	size_t attributeCount = mTable->GetAttributeCount();

	for (size_t attriubteIndex = 0; attriubteIndex < attributeCount; ++attriubteIndex)
	{
		const auto& attribute = mTable->GetAttribute(attriubteIndex);

		const auto cellSizeConstraints = attribute->mHeaderContainer.GetSizeConstraints();

		axisP(sizeConstraints.Minimum) += axisP(cellSizeConstraints.Minimum);
		axisS(sizeConstraints.Minimum) = max(axisS(sizeConstraints.Minimum), axisS(cellSizeConstraints.Minimum));
		Z(sizeConstraints.Minimum) = max(Z(sizeConstraints.Minimum), Z(cellSizeConstraints.Minimum));

		axisP(sizeConstraints.Maximum) += axisP(cellSizeConstraints.Maximum);
		axisS(sizeConstraints.Maximum) = max(axisS(sizeConstraints.Maximum), axisS(cellSizeConstraints.Maximum));
		Z(sizeConstraints.Maximum) = max(Z(sizeConstraints.Maximum), Z(cellSizeConstraints.Maximum));

		axisP(sizeConstraints.Preferred) += axisP(cellSizeConstraints.Preferred);
		axisS(sizeConstraints.Preferred) = max(axisS(sizeConstraints.Preferred), axisS(cellSizeConstraints.Preferred));
		Z(sizeConstraints.Preferred) = max(Z(sizeConstraints.Preferred), Z(cellSizeConstraints.Preferred));
	}

	SetSizeConstraints(sizeConstraints);
}
