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

Symbol IntentClass::GetName() const
{
	return mImpl->Name;
}

const IntentClassInfo& IntentClass::GetInfo() const
{
	return mImpl->Info;
}

bool IntentClass::SubtypeOf(const IntentClass& type) const
{
	if (*this == type)
		return true;
	else
	{
		const auto& directBase = GetInfo().DirectIntentBase;

		if (directBase and directBase->SubtypeOf(type))
			return true;
	}

	return false;
}

bool ActivityIntentClass::SubtypeOf(const ActivityIntentClass& type) const
{
	if (*this == type)
		return true;
	else
	{
		const auto& directBase = GetInfo().DirectIntentBase;

		if (directBase and directBase->SubtypeOf(type))
			return true;
	}

	return false;
}

bool ServiceIntentClass::SubtypeOf(const ServiceIntentClass& type) const
{
	if (*this == type)
		return true;
	else
	{
		const auto& directBase = GetInfo().DirectIntentBase;

		if (directBase and directBase->SubtypeOf(type))
			return true;
	}

	return false;
}

ActivityIntentClass::ActivityIntentClass(IntentClass value) :
	mValue(move(value))
{
	if (!mValue.SubtypeOf(Intents::GetClasses().Activity))
		throw bad_cast();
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

const IntentClassInfo& ActivityIntentClass::GetInfo() const
{
	return mValue.GetInfo();
}

ServiceIntentClass::ServiceIntentClass(IntentClass value) :
	mValue(move(value))
{
	if (!mValue.SubtypeOf(Intents::GetClasses().Service))
		throw bad_cast();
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

const IntentClassInfo& ServiceIntentClass::GetInfo() const
{
	return mValue.GetInfo();
}
