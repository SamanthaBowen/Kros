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

#include "ActivityIntent.hpp"

#include "Intents.hpp"
#include "IntentType.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

ActivityIntentClass ActivityIntent::GetBaseClass()
{
	return Intents::GetClasses().Activity;
}

ActivityIntent::ActivityIntent(ActivityIntentClass class_, ResourceIdentifier resource, Struct optionArguments) :
	mClass(move(class_)),
	mResource(move(resource)),
	mOptionArguments(move(optionArguments))
{
}

ActivityIntent::operator Intent() const
{
	auto arguments = mOptionArguments.GetMemberOverrides();
	arguments.emplace(symbols::ActivityIntent::Resource::symbol(), uri(mResource));

	return Intent(mClass, Struct(move(arguments)));
}

bool ActivityIntent::Is(const ActivityIntentType& type) const
{
	return mClass.SubtypeOf(type.Class);
}
