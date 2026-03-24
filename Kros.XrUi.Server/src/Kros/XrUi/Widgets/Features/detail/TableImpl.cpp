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

#include "TableImpl.hpp"

#include "TableAttributeImpl.hpp"
#include "TableEntryImpl.hpp"
#include "TableHeaderImpl.hpp"


#include "../Label.hpp"
using namespace std;
using namespace std::placeholders;
using namespace boost::signals2;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets::Containers;
using namespace Kros::XrUi::Widgets::Features::detail;

struct TableImpl::AttributeInfo
{
	TableAttributeImpl* Widget;
	scoped_connection PoseChangedConnection;

	AttributeInfo(TableAttributeImpl* widget, scoped_connection poseChangedConnection) :
		Widget(move(widget)),
		PoseChangedConnection(move(poseChangedConnection))
	{
	}
};

TableImpl::TableImpl(TableEntryImpl* (*getEntryImpl)(Widget*)) :
	mGetEntryImpl(getEntryImpl),
	mAttributesContainer(make_unique<LinearContainer>(Styling::DirectionSpec::Next)),
	mPrimaryContainer(make_unique<LinearContainer>(Styling::DirectionSpec::NextLine)),
	mEntriesContainer(make_unique<LinearContainer>(Styling::DirectionSpec::NextLine)),
	mHeader(make_unique<TableHeaderImpl>())
{
	AddChildUnowned(mAttributesContainer);
	AddChildUnowned(mPrimaryContainer);

	mHeader->mTable = this;
	mHeader->SetSpecifiedIsPresented(true);

	mPrimaryContainer->AddWidgetUnowned(mHeader);
	mPrimaryContainer->AddWidgetUnowned(mEntriesContainer);

	mHeader->SetSpecifiedSize(LogicalSizeSpec { SizeLengthContainerRatio(1), SizeLengthSpec::Auto });
	mEntriesContainer->SetSpecifiedSize(SizeLengthContainerRatio(1));

	// We don't need to keep scoped connections since the lifetimes of the table and the inner containers are the same.
	mAttributesContainer->AddSizeConstraintsChangedHandler(bind(&TableImpl::UpdateSizeConstraints, this));
	mPrimaryContainer->AddSizeConstraintsChangedHandler(bind(&TableImpl::UpdateSizeConstraints, this));
}

TableImpl::~TableImpl()
{
}

bool TableImpl::GetHeaderIsVisible() const
{
	return mHeader->GetSpecifiedIsPresented();
}

void TableImpl::SetHeaderIsVisible(bool headerVisible)
{
	mHeader->SetSpecifiedIsPresented(headerVisible);

	for (size_t attributeIndex = 0; attributeIndex < mAttributes.size(); ++attributeIndex)
	{
		const auto attribute = GetAttribute(attributeIndex);

		attribute->UpdateHeaderCellPresentation();
		attribute->UpdateSizeConstraints(attributeIndex);
	}
}

void TableImpl::AddAttribute(size_t index, TableAttributeImpl* attribute)
{
	attribute->mTable = this;

	mAttributes.emplace
	(
		mAttributes.begin() + index,
		attribute,
		attribute->AddPoseChangedHandler(bind(&TableImpl::UpdateCellPoses, this, attribute))
	);

	mAttributesContainer->AddWidget(attribute, index);

	for (const auto entry : mEntries)
		mGetEntryImpl(entry)->AddCell(index);
	
	attribute->UpdateSizeConstraints(index);
	mHeader->UpdateSizeConstraints();
}

void TableImpl::AddEntry(size_t index, Widget* entry)
{
	const auto entryImpl = mGetEntryImpl(entry);
	entryImpl->mTable = this;

	mEntries.insert(mEntries.begin() + index, entry);
	mEntriesContainer->AddWidget(entry, index);

	for (size_t attributeIndex = 0; attributeIndex < mAttributes.size(); ++attributeIndex)
	{
		const auto& attribute = mAttributes[attributeIndex].Widget;
		entryImpl->AddCell(attributeIndex);
		attribute->UpdateSizeConstraints(attributeIndex);
	}

	mHeader->UpdateSizeConstraints();
}

void TableImpl::RemoveAttribute(size_t index)
{
	for (const auto entry : mEntries)
		mGetEntryImpl(entry)->SetCell(index, nullptr);

	mAttributes[index].Widget->mTable = nullptr;
	mAttributes.erase(mAttributes.begin() + index);

	for (const auto entry : mEntries)
		mGetEntryImpl(entry)->RemoveCell(index);

	mHeader->UpdateSizeConstraints();
}

void TableImpl::RemoveEntry(size_t index)
{
	mGetEntryImpl(mEntries[index])->mTable = nullptr;
	mEntries.erase(mEntries.begin() + index);

	for (size_t attributeIndex = 0; attributeIndex < mAttributes.size(); ++attributeIndex)
		mAttributes[attributeIndex].Widget->UpdateSizeConstraints(attributeIndex);

	mHeader->UpdateSizeConstraints();
}

void TableImpl::SetCell(TableAttributeImpl* attribute, Widget* entry, unique_ptr<Widget> widget)
{
	mGetEntryImpl(entry)->SetCell(GetAttributeIndex(attribute), move(widget));
}

size_t TableImpl::GetAttributeCount() const
{
	return mAttributes.size();
}

size_t TableImpl::GetEntryCount() const
{
	return mEntries.size();
}

TableAttributeImpl* TableImpl::GetAttribute(size_t index)
{
	return mAttributes[index].Widget;
}

size_t TableImpl::GetAttributeIndex(TableAttributeImpl* attribute)
{
	const auto attributeIter = find_if(mAttributes.begin(), mAttributes.end(), [attribute](const auto& info) { return info.Widget == attribute; });
	return distance(mAttributes.begin(), attributeIter);
}

void TableImpl::HandleSizeChanged(const Size& oldSize, const Size& newSize)
{
	// TODO: Subtract back Margin, Frame, and Padding?
	SetArrangementSize(mAttributesContainer.get(), newSize);
	SetArrangementSize(mPrimaryContainer.get(), newSize);

	for (size_t attributeIndex = 0; attributeIndex < mAttributes.size(); ++attributeIndex)
		mAttributes[attributeIndex].Widget->UpdateHeaderCellPresentation();

	for (const auto entry : mEntries)
	{
		const auto entryImpl = mGetEntryImpl(entry);

		for (size_t attributeIndex = 0; attributeIndex < mAttributes.size(); ++attributeIndex)
			entryImpl->UpdateCellSize(attributeIndex);
	}
}

void TableImpl::UpdateSizeConstraints()
{
	const auto attributesSizeConstraints = mAttributesContainer->GetSizeConstraints();
	const auto primarySizeConstraints = mPrimaryContainer->GetSizeConstraints();

	// TODO: Subtract back Margin, Frame, and Padding?
	SizeConstraints sizeConstraints;

	X(sizeConstraints.Minimum) = max(X(attributesSizeConstraints.Minimum), X(primarySizeConstraints.Minimum));
	Y(sizeConstraints.Minimum) = max(Y(attributesSizeConstraints.Minimum), Y(primarySizeConstraints.Minimum));
	Z(sizeConstraints.Minimum) = max(Z(attributesSizeConstraints.Minimum), Z(primarySizeConstraints.Minimum));

	X(sizeConstraints.Maximum) = max(X(attributesSizeConstraints.Maximum), X(primarySizeConstraints.Maximum));
	Y(sizeConstraints.Maximum) = max(Y(attributesSizeConstraints.Maximum), Y(primarySizeConstraints.Maximum));
	Z(sizeConstraints.Maximum) = max(Z(attributesSizeConstraints.Maximum), Z(primarySizeConstraints.Maximum));

	X(sizeConstraints.Preferred) = max(X(attributesSizeConstraints.Preferred), X(primarySizeConstraints.Preferred));
	Y(sizeConstraints.Preferred) = max(Y(attributesSizeConstraints.Preferred), Y(primarySizeConstraints.Preferred));
	Z(sizeConstraints.Preferred) = max(Z(attributesSizeConstraints.Preferred), Z(primarySizeConstraints.Preferred));

	SetSizeConstraints(sizeConstraints);
}

void TableImpl::UpdateCellPoses(TableAttributeImpl* attribute)
{
	const auto attributeIter = find_if(mAttributes.begin(), mAttributes.end(), [attribute](const auto& info) { return info.Widget == attribute; });
	const auto attributeIndex = distance(mAttributes.begin(), attributeIter);

	if (mAttributes.size() <= attributeIndex)
		throw logic_error("Internal Kros Error: Table Attribute not found in list.");

	for (const auto entry : mEntries)
		mGetEntryImpl(entry)->UpdateCellPose(attributeIndex);
}
