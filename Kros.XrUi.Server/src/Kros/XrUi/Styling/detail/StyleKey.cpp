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

#include "StyleKey.hpp"

#include <vector>
#include <Kros/Utils/Hash/hash.hpp>
#include "Kros/XrUi/StylableEntity.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::XrUi;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Styling::detail;

SimpleStyleKey::SimpleStyleKey() :
	Type(typeid(void))
{
}

SimpleStyleKey::SimpleStyleKey(const StylableEntity *entity) :
	Type(typeid(void))
{
	Update(entity);
}

void SimpleStyleKey::AndAssign(const SimpleStyleKeyMask &rhs)
{
	vector<StyleTag> tagsToRemove;
	tagsToRemove.reserve(Tags.size());

	for (const auto &keyTag : Tags)
	{
		if (!rhs.Tags.count(keyTag))
			tagsToRemove.emplace_back(keyTag);
	}

	for (const auto &tagToRemove : tagsToRemove)
		Tags.erase(tagToRemove);

	PseudoTags = PseudoTags & rhs.PseudoTags;
}

bool SimpleStyleKey::operator ==(const SimpleStyleKey &rhs) const
{
	return
		(Type == rhs.Type) and
		(Tags == rhs.Tags) and
		(PseudoTags == rhs.PseudoTags);
}

bool SimpleStyleKey::operator !=(const SimpleStyleKey &rhs) const
{
	return
		(Type != rhs.Type) or
		(Tags != rhs.Tags) or
		(PseudoTags != rhs.PseudoTags);
}

void SimpleStyleKey::Update(const StylableEntity *entity)
{
	Type = typeid(*entity);
	Tags = entity->GetSpecifiedStyle().GetTags();

	PseudoTags.clear();
	const auto pseudoTags = entity->GetStylePseudoTags();
	PseudoTags.insert(pseudoTags.first, pseudoTags.second);
}

size_t SimpleStyleKey::hash_code() const
{
	return
		combined_hash
		(
			Type,
			Tags,
			PseudoTags
		);
}

StyleKey::StyleKey() :
	mDirectParent(nullptr)
{
	Rehash();
}

StyleKey::StyleKey(const StylableEntity *entity) :
	mSimple(entity)
{
	if (const auto parent = dynamic_cast<const StylableEntity *>(entity->GetParent()))
		mDirectParent = parent->mStyleKeyMasked;
	else
		mDirectParent = nullptr;

	Rehash();
}

bool StyleKey::operator ==(const StyleKey &rhs) const
{
	return
		(mSimple == rhs.mSimple) and
		(mDirectParent == rhs.mDirectParent);
}

bool StyleKey::operator !=(const StyleKey &rhs) const
{
	return
		(mSimple != rhs.mSimple) or
		(mDirectParent != rhs.mDirectParent);
}

void StyleKey::AndAssign(const StyleKeyMask &rhs)
{
	mSimple &= rhs.Simple;

	if (mDirectParent)
	{
		if (rhs.DirectParent)
			*mDirectParent &= *(rhs.DirectParent);
		else
			mDirectParent = nullptr;
	}
}

void StyleKey::UpdateSimple(const StylableEntity *entity)
{
	mSimple.Update(entity);
	Rehash();
}

void StyleKey::Update(const StylableEntity *entity)
{
	mSimple.Update(entity);
	
	if (const auto parent = dynamic_cast<const StylableEntity *>(entity->GetParent()))
		mDirectParent = parent->mStyleKeyMasked;
	else
		mDirectParent = nullptr;

	Rehash();
}

void StyleKey::Rehash()
{
	if (mDirectParent)
		mHash = combined_hash(mSimple, *mDirectParent);
	else
		mHash = combined_hash(mSimple, nullptr);
}
