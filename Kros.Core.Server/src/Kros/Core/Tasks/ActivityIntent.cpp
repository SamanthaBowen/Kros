#include "ActivityIntent.hpp"

#include "Intents.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

ActivityIntentClass ActivityIntent::GetBaseClass()
{
	return Intents::GetClasses().Activity;
}

ActivityIntent::operator Intent() const
{
	auto arguments = mOptionArguments.GetMemberOverrides();
	arguments.emplace(symbols::ActivityIntent::Resource::symbol(), uri(mResource));

	return Intent(mClass, Struct(move(arguments)));
}
