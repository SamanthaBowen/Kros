#include "ServiceIntent.hpp"

using namespace std;
using namespace Kros::Core;

ServiceIntent::ServiceIntent(ServiceIntentClass class_, Struct arguments) :
	mClass(move(class_)),
	mArguments(move(arguments))
{
}
