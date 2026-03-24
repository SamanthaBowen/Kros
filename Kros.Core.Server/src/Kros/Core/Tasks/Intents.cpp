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
