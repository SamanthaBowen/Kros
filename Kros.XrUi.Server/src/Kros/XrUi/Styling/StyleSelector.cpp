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

#include "StyleSelector.hpp"

#include "Kros/XrUi/StylableEntity.hpp"
#include "Kros/XrUi/Widgets/Widget.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::XrUi;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Styling::detail;
using namespace Kros::XrUi::Widgets;

unordered_map<type_index, bool (*)(const StylableEntity *)> SimpleStyleSelector::sIsFunctions;

SimpleStyleSelector::SimpleStyleSelector(StyleTag tag) :
	mTags({ tag })
{
}

SimpleStyleSelector::SimpleStyleSelector(StylePseudoTag tag) :
	mPseudoTags({ tag })
{
}

SimpleStyleSelector::SimpleStyleSelector(type_index type) :
	mTypes({ type })
{
}

StyleSelector::StyleSelector(SimpleStyleSelector &&other) :
	mSimple(move(other))
{
}

namespace
{
	template <typename T>
	unordered_set<T> Merge(const unordered_set<T> &lhs, const unordered_set<T> &rhs)
	{
		unordered_set<T> result = lhs;
		
		result.insert(rhs.begin(), rhs.end());
		return result;
	}
	
	template <typename T>
	unordered_set<T> Merge(unordered_set<T> &&lhs, unordered_set<T> &&rhs)
	{
		unordered_set<T> result = move(lhs);
		
		result.insert(rhs.begin(), rhs.end());
		rhs.clear();
		
		return result;
	}
}

SimpleStyleSelector SimpleStyleSelector::operator &(const SimpleStyleSelector &rhs) const&
{
	SimpleStyleSelector result;

	result.mTags = Merge(mTags, rhs.mTags);
	result.mPseudoTags = Merge(mPseudoTags, rhs.mPseudoTags);
	result.mTypes = Merge(mTypes, rhs.mTypes);

	return result;
}

SimpleStyleSelector SimpleStyleSelector::operator &(SimpleStyleSelector &&rhs) &&
{
	SimpleStyleSelector result;

	result.mTags = Merge(move(mTags), move(rhs.mTags));
	result.mPseudoTags = Merge(move(mPseudoTags), move(rhs.mPseudoTags));
	result.mTypes = Merge(move(mTypes), move(rhs.mTypes));

	return result;
}

void SimpleStyleSelector::WriteToStringStream(stringstream &stream) const
{
	if (mTypes.size() > 1)
	{
		stream << "(";

		bool firstType = true;

		for (const auto &type : mTypes)
		{
			if (firstType)
				firstType = false;
			else
				stream << ", ";

			stream << type.name(); // TODO: ABI parse
		}

		stream << ")";
	}
	else if (mTypes.size() == 1)
		stream << mTypes.begin()->name(); // TODO: ABI parse

	for (const auto &tag : mTags)
		stream << "." << Styling::to_string(tag);

	for (const auto &tag : mPseudoTags)
		stream << ":" << Styling::to_string(tag);
}

bool SimpleStyleSelector::Selects(const StylableEntity *entity) const
{
	if (entity)
	{
		for (const auto tag : mTags)
		{
			if (!entity->GetHasStyleTag(tag))
				return false;
		}
	}
	else if (!mTags.empty())
		return false;

	for (const auto tag : mPseudoTags)
	{
		if (!entity->GetHasStylePseudoTag(tag))
			return false;
	}

	for (const auto type : mTypes)
	{
		if (!sIsFunctions.at(type)(entity))
			return false;
	}

	return true;
}

void SimpleStyleSelector::SetKeyMask(SimpleStyleKeyMask &mask) const
{
	mask.Tags.insert(mTags.begin(), mTags.end());
	mask.PseudoTags.insert(mPseudoTags.begin(), mPseudoTags.end());
}

StyleSelector StyleSelector::operator !() const&
{
	StyleSelector result;

	if (mNotSelector)
		throw logic_error("Internal Kros Error: Applying the not operator to a selector with a not operated subselector is not implemented yet.");

	result.mNotSelector = *this;

	return result;
}

StyleSelector StyleSelector::operator !() &&
{
	StyleSelector result;

	if (mNotSelector)
		throw logic_error("Internal Kros Error: Applying the not operator to a selector with a not operated subselector is not implemented yet.");

	result.mNotSelector = move(*this);

	return result;
}

StyleSelector StyleSelector::operator &(const StyleSelector &rhs) const&
{
	StyleSelector result;

	result.mSimple = mSimple & rhs.mSimple;
	result.mDirectParentSelector = mDirectParentSelector ? (rhs.mDirectParentSelector ? (*mDirectParentSelector & *rhs.mDirectParentSelector) : mDirectParentSelector) : rhs.mDirectParentSelector;
	//result.mIndirectParentSelector = mIndirectParentSelector ? (rhs.mIndirectParentSelector ? (*mIndirectParentSelector & *rhs.mIndirectParentSelector) : mIndirectParentSelector) : rhs.mIndirectParentSelector;

	if (mNotSelector and rhs.mNotSelector)
		throw logic_error("Internal Kros Error: Applying the and operator to two selectors each with a not operated subselector is not implemented yet.");
	else if (mNotSelector)
		result.mNotSelector = mNotSelector;
	else if (rhs.mNotSelector)
		result.mNotSelector = rhs.mNotSelector;

	return result;
}

StyleSelector StyleSelector::operator &(StyleSelector &&rhs) &&
{
	StyleSelector result;

	result.mSimple = move(mSimple) & move(rhs.mSimple);

	if (mDirectParentSelector and rhs.mDirectParentSelector)
	{
		result.mDirectParentSelector = *move(mDirectParentSelector) & *move(rhs.mDirectParentSelector);
		mDirectParentSelector = nullptr;
		rhs.mDirectParentSelector = nullptr;
	}
	else if (mDirectParentSelector)
		result.mDirectParentSelector = move(mDirectParentSelector);
	else if (rhs.mDirectParentSelector)
		result.mDirectParentSelector = move(rhs.mDirectParentSelector);

	/*
	if (mIndirectParentSelector and rhs.mIndirectParentSelector)
	{
		// TODO: This is wrong, because "(there exists x element of A) and (there exists x element of B)" ≠ "(there exists x element of A ∩ B)"
		result.mIndirectParentSelector = *move(mIndirectParentSelector) & *move(rhs.mIndirectParentSelector);
		mIndirectParentSelector = nullptr;
		rhs.mIndirectParentSelector = nullptr;
	}
	else if (mIndirectParentSelector)
		result.mIndirectParentSelector = move(mIndirectParentSelector);
	else if (rhs.mIndirectParentSelector)
		result.mIndirectParentSelector = move(rhs.mIndirectParentSelector);
	*/
	
	return result;
}

bool StyleSelector::Selects(const StylableEntity *entity) const
{
	if (!mSimple.Selects(entity))
		return false;

	if (mDirectParentSelector)
	{
		if (!entity)
			return false;
		
		if (const auto parent = dynamic_cast<const StylableEntity *>(entity->GetParent()))
		{
			if (!mDirectParentSelector->Selects(parent))
				return false;
		}
		else
			return false;
	}

	/*
	if (mIndirectParentSelector)
	{
		if (!entity)
			return false;

		bool foundSelectedIndirectParent = false;

		for (auto indirectParent = entity->GetParent(); indirectParent != nullptr; indirectParent = indirectParent->GetParent())
		{
			if (const auto indirectParentStylable = dynamic_cast<const StylableEntity *>(indirectParent))
			{
				if (mIndirectParentSelector->Selects(indirectParentStylable))
				{
					foundSelectedIndirectParent = true;
					break;
				}
			}
		}

		if (!foundSelectedIndirectParent)
			return false;
	}
	*/

	if (mNotSelector)
	{
		if (mNotSelector->Selects(entity))
			return false;
	}

	return true;
}

void StyleSelector::SetKeyMask(StyleKeyMask &mask) const
{
	mSimple.SetKeyMask(mask.Simple);

	if (mDirectParentSelector)
	{
		if (!mask.DirectParent)
			mask.DirectParent = make_value<StyleKeyMask>();

		mDirectParentSelector->SetKeyMask(mask);
	}

	if (mNotSelector)
		mNotSelector->SetKeyMask(mask);
}

string StyleSelector::to_string() const
{
	if (*this == GetUniversalSelector())
		return "*";

	stringstream builder;

	// TODO: This will be wrong if there is both an IndirectParentSelector and a DirectParentSelector.
	/*
	if (mIndirectParentSelector)
		builder << mIndirectParentSelector->to_string() << " ";
	*/

	if (mDirectParentSelector)
		builder << mDirectParentSelector->to_string() << " > ";

	mSimple.WriteToStringStream(builder);

	return builder.str();
}
