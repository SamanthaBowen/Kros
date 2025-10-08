#include "IntentClass.hpp"

#include "Intents.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

struct detail::IntentClassImpl
{
	Symbol Name;
	IntentClassInfo Info;
};

IntentClass::IntentClass(Symbol name, IntentClassInfo info) :
	mImpl(make_shared<IntentClassImpl>(move(name), move(info)))
{
}

IntentClass::~IntentClass()
{
}

ActivityIntentClass::ActivityIntentClass(Symbol name, IntentClassInfo info) :
	mValue(move(name), move(info))
{
}

ActivityIntentClass::ActivityIntentClass(Symbol name) :
	ActivityIntentClass(move(name), Intents::GetClasses().Activity)
{
}

ActivityIntentClass::ActivityIntentClass(Symbol name, ActivityIntentClass directIntentBase) :
	mValue(move(name), IntentClassInfo { move(directIntentBase) })
{
}

ActivityIntentClass::operator IntentClass() const
{
	return mValue;
}

ServiceIntentClass::ServiceIntentClass(Symbol name, IntentClassInfo info) :
	mValue(move(name), move(info))
{
}

ServiceIntentClass::ServiceIntentClass(Symbol name) :
	ServiceIntentClass(move(name), Intents::GetClasses().Service)
{
}

ServiceIntentClass::ServiceIntentClass(Symbol name, ServiceIntentClass directIntentBase) :
	mValue(move(name), IntentClassInfo { move(directIntentBase) })
{
}

ServiceIntentClass::operator IntentClass() const
{
	return mValue;
}
