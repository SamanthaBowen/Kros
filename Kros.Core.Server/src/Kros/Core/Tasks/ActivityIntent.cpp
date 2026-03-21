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
