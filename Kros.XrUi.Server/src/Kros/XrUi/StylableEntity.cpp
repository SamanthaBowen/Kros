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

#include "StylableEntity.hpp"

using namespace std;
using namespace Kros::Utils::Text;
using namespace Kros::XrUi;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Styling::detail;

StylableEntity::StylableEntity(const utf8 &name) :
	Entity(name),
	mPreviousStylesheetProvider(nullptr)
{
}

StylableEntity::StylableEntity(utf8 &&name) :
	Entity(move(name)),
	mPreviousStylesheetProvider(nullptr)
{
}

const Styling::StyleSpec &StylableEntity::GetSpecifiedStyle() const
{
	return mStyleSpecified;
}

void StylableEntity::SetSpecifiedStyle(Styling::StyleSpec style)
{
	auto oldStyleSpecified = exchange(mStyleSpecified, move(style));
	
	if (mStyleSpecified.GetTags() != oldStyleSpecified.GetTags())
		InvalidateStyleKey();
	else
		InvalidateSpecifiedStyleBlock();
}

const Style &StylableEntity::GetEffectiveStyle() const
{
	return mStyleEffective;
}

bool StylableEntity::GetHasStyleTag(Styling::StyleTag tag) const
{
	return (mStyleSpecified.GetTags().count(tag) > 0);
}

StyleBlock StylableEntity::GetCascadedStyle() const
{
	auto block = mStyleSpecified.GetBlock();

	// Cascade Stylesheets
	for (const Entity *stylesheetProvider = this; stylesheetProvider != nullptr; stylesheetProvider = stylesheetProvider->GetParent())
	{
		if (const auto &stylesheet = stylesheetProvider->GetSpecifiedStylesheet())
			block.Cascade(stylesheet->GetCascadedBlock(this));
	}

	return block;
}

optional<reference_wrapper<const Style>> StylableEntity::GetInheritedStyle() const
{
	static const Style sDefaultStyle;

	if (const auto parent = GetParent())
		return parent->GetEffectiveStyle();
	else
		return sDefaultStyle;
}

StyleKeyMask StylableEntity::GetCascadedStyleKeyMask() const
{
	StyleKeyMask cascadedKeyMask;

	for (const StylableEntity *stylesheetProvider = this; stylesheetProvider != nullptr; stylesheetProvider = stylesheetProvider->mPreviousStylesheetProvider)
	{
		if (const auto &stylesheet = stylesheetProvider->GetSpecifiedStylesheet())
			cascadedKeyMask |= stylesheet->mKeyMask;
	}

	return cascadedKeyMask;
}

void StylableEntity::InvalidateStyleKey()
{
	const auto oldKey = exchange(mStyleKeyMasked, StyleKey(this) & GetCascadedStyleKeyMask());

	if (mStyleKeyMasked != oldKey)
	{
		auto cascaded = GetCascadedStyle();
		auto inheritedStyle = GetInheritedStyle();
		Style oldStyle = exchange(mStyleEffective, move(cascaded).Compute(move(inheritedStyle)));
		const auto &newStyle = mStyleEffective;

		for (const auto child : GetChildren())
			child->InvalidateParentStyleKey();

		HandleEffectiveStyleChanged(oldStyle, newStyle);
		mStyleEffectiveChanged(oldStyle, newStyle);
	}
}

void StylableEntity::InvalidateParentStyleKey()
{
	const auto oldKey = exchange(mStyleKeyMasked, StyleKey(this) & GetCascadedStyleKeyMask());

	auto cascaded = GetCascadedStyle();
	auto inheritedStyle = GetInheritedStyle();
	Style oldStyle = exchange(mStyleEffective, move(cascaded).Compute(move(inheritedStyle)));
	const auto &newStyle = mStyleEffective;

	if (mStyleKeyMasked != oldKey)
	{
		for (const auto child : GetChildren())
			child->InvalidateParentStyleKey();
	}
	else
	{
		for (const auto child : GetChildren())
			child->InvalidateInheritedStyle();
	}

	HandleEffectiveStyleChanged(oldStyle, newStyle);
	mStyleEffectiveChanged(oldStyle, newStyle);
}

void StylableEntity::InvalidateStylesheets()
{
	// Update Previous Stylesheet Provider Pointer
	mPreviousStylesheetProvider = nullptr;
	for (const Entity *stylesheetProvider = this->GetParent(); stylesheetProvider != nullptr; stylesheetProvider = stylesheetProvider->GetParent())
	{
		if (const auto stylesheetProviderSe = dynamic_cast<const StylableEntity *>(stylesheetProvider))
		{
			if (const auto &stylesheet = stylesheetProvider->GetSpecifiedStylesheet())
				mPreviousStylesheetProvider = stylesheetProviderSe;
			else
				mPreviousStylesheetProvider = stylesheetProviderSe->mPreviousStylesheetProvider;
			
			break;
		}
	}
	
	UpdateStyleKey();

	auto cascaded = GetCascadedStyle();
	auto inheritedStyle = GetInheritedStyle();
	Style oldStyle = exchange(mStyleEffective, move(cascaded).Compute(move(inheritedStyle)));
	const auto &newStyle = mStyleEffective;

	for (const auto child : GetChildren())
		child->InvalidateStylesheets();

	HandleEffectiveStyleChanged(oldStyle, newStyle);
	mStyleEffectiveChanged(oldStyle, newStyle);
}

void StylableEntity::InvalidateSpecifiedStyleBlock()
{
	auto cascaded = GetCascadedStyle();
	auto inheritedStyle = GetInheritedStyle();
	Style oldStyle = exchange(mStyleEffective, move(cascaded).Compute(move(inheritedStyle)));
	const auto &newStyle = mStyleEffective;

	for (const auto child : GetChildren())
		child->InvalidateInheritedStyle();

	HandleEffectiveStyleChanged(oldStyle, newStyle);
	mStyleEffectiveChanged(oldStyle, newStyle);
}

void StylableEntity::InvalidateInheritedStyle()
{
	auto cascaded = GetCascadedStyle();

	if (!cascaded.GetIsFullySpecified())
	{
		auto inheritedStyle = GetInheritedStyle();
		Style oldStyle = exchange(mStyleEffective, move(cascaded).Compute(move(inheritedStyle)));
		const auto &newStyle = mStyleEffective;

		for (const auto child : GetChildren())
			child->InvalidateInheritedStyle();

		HandleEffectiveStyleChanged(oldStyle, newStyle);
		mStyleEffectiveChanged(oldStyle, newStyle);
	}
}

void StylableEntity::UpdateStyleKey()
{
	mStyleKeyMasked = StyleKey(this) & GetCascadedStyleKeyMask();
}
