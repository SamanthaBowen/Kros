#include "ServiceIntent.hpp"

#include "Intents.hpp"

using namespace std;
using namespace Kros::Core;

ServiceIntentClass ServiceIntent::GetBaseClass()
{
	return Intents::GetClasses().Service;
}

ServiceIntent::ServiceIntent(ServiceIntentClass class_, Struct arguments) :
	mClass(move(class_)),
	mArguments(move(arguments))
{
}
