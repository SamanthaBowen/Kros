#include "Intents.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Intents;

Intents::Classes::Classes() :
	// Activity
	Activity(symbols::ActivityIntent::symbol(), {nullopt}),
	Open(symbols::Intents::Open::symbol(), Activity),
	View(symbols::Intents::Open::symbol(), Open),
	Edit(symbols::Intents::Open::symbol(), Open),
	Play(symbols::Intents::Open::symbol(), Open),
	// Service
	Service(symbols::ServiceIntent::symbol(), {nullopt}),
	ActivateSystem(symbols::Intents::detail::ActivateSystem::symbol(), Service),
	ActivateSession(symbols::Intents::detail::ActivateSession::symbol(), Service)
{
}

const Intents::Classes& Intents::GetClasses()
{
	static Classes sClasses;

	return sClasses;
}

ActivateSystemIntent::ActivateSystemIntent() :
	ActivateSystemIntent(Struct {})
{
}

ActivateSystemIntent::ActivateSystemIntent(Struct arguments) :
	mArguments(move(arguments))
{
}

ActivateSessionIntent::ActivateSessionIntent() :
	ActivateSessionIntent(Struct {})
{
}

ActivateSessionIntent::ActivateSessionIntent(Struct arguments) :
	mArguments(move(arguments))
{
}
