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

#include "System.hpp"

#include <Kros/Core/interface.hpp>
#include <Kros/Core/Symbolic/Standard/Standard.hpp>

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Intents;

Symbol System::symbol()
{
	return symbols::System::symbol();
}

OpaqueClass System::symbolic_type()
{
	static const OpaqueClass gSymbolicType = OpaqueClass::Export<System>();

	return gSymbolicType;
}

System::System(ActivateSystemIntent intent) :
	Opaque(symbolic_type()),
	Domain(nullptr),
	Service(move(intent)),
	mInterfaceRegistrationStandard(RegisterInterfaceDefinition(Standard::definition())),
	mInterfaceRegistrationKrosCore(RegisterInterfaceDefinition(Kros::Core::definition()))
{
}
