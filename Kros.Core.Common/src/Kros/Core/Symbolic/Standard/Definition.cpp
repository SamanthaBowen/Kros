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

#include <Kros/Core/Symbolic/Standard/Standard.hpp>

#include "Kros/Core/Symbolic/IntrinsicProcs.hpp"

using namespace std;
using namespace Kros;
using namespace Kros::Utils::Text;
using namespace Kros::Core;
using namespace Kros::Core::Expressions;

// Functions and Procedures
FiatDataClass Standard::Lambda::value() { static auto val = Core::FiatDataClass::Export<Core::Lambda>(); return val; }
FiatDataClass Standard::ReturnProc::value() { static auto val = Core::FiatDataClass::Export<Core::ReturnProc>(); return val; }

// Reflection
FiatDataClass Standard::Access::value()					{ static auto val = Core::FiatDataClass::Export<Core::Expressions::Access>(); return val; }
FiatDataClass Standard::Apply::value()					{ static auto val = Core::FiatDataClass::Export<Core::Expressions::Apply>(); return val; }
FiatDataClass Standard::Invoke::value()					{ static auto val = Core::FiatDataClass::Export<Core::Expressions::Invoke>(); return val; }
FiatDataClass Standard::Literal::value()				{ static auto val = Core::FiatDataClass::Export<Core::Expressions::Literal>(); return val; }
FiatDataClass Standard::Placeholder::value()			{ static auto val = Core::FiatDataClass::Export<Core::Expressions::Placeholder>(); return val; }
FiatDataClass Standard::ComposeLambda::value()			{ static auto val = Core::FiatDataClass::Export<Core::Expressions::ComposeLambda>(); return val; }
FiatDataClass Standard::ComposeList::value()			{ static auto val = Core::FiatDataClass::Export<Core::Expressions::ComposeList>(); return val; }
FiatDataClass Standard::ComposeStruct::value()			{ static auto val = Core::FiatDataClass::Export<Core::Expressions::ComposeStruct>(); return val; }
