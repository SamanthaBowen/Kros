#include "Intent.hpp"

using namespace std;
using namespace Kros::Core;

Intent::Intent(IntentClass class_, Struct arguments) :
	mClass(move(class_)),
	mArguments(move(arguments))
{
}
