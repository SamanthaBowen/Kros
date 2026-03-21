#include "Intent.hpp"

#include "IntentType.hpp"

using namespace std;
using namespace Kros::Core;

Intent::Intent(IntentClass class_, Struct arguments) :
	mClass(move(class_)),
	mArguments(move(arguments))
{
}

bool Intent::Is(const IntentType& type) const
{
	return mClass.SubtypeOf(type.Class);
}
