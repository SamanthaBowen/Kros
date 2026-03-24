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

#include "Activity.hpp"

#include <Kros/Core/detail/symbols.hpp>
#include <Kros/Core/Symbolic/RootObject.hpp>
#include <Kros/Core/Symbolic/Expressions/Access.hpp>
#include <Kros/Core/Symbolic/Expressions/Literal.hpp>

#include "Kros/Core/Symbolic/Opaques/detail/OpaqueClassManager.hpp"

#include "Kros/Core/Contexts/Context.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Expressions;

namespace
{
	auto gOpaqueClassRegistration = OpaqueClassManager::Register<Activity>();
}

Symbol Activity::symbol()
{
	return detail::symbols::Activity::symbol();
}

OpaqueClass Activity::symbolic_type()
{
	static const OpaqueClass gSymbolicType =
		object_cast<OpaqueClass>(ThisContext::Evaluate(Access { (Expression)Literal { RootObject() }, symbol() }));

	return gSymbolicType;
}

Activity::Activity(OpaqueAccess access) :
	Opaque(access),
	Task(move(access))
{
}
