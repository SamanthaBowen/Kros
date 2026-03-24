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

#include "OpaqueConstructorFuncExport.hpp"

#include <Kros/Core/Symbolic/IntrinsicProcs.hpp>
#include <Kros/Core/Symbolic/Lambda.hpp>
#include <Kros/Core/Symbolic/Void.hpp>
#include <Kros/Core/Symbolic/Expressions/Literal.hpp>

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

Function OpaqueConstructorFuncExportImpl::GenerateTrivialConstructorFunctionImplementation()
{
	/*
		Server-side construction is already handled just by creation, and Core server stuff will never have bases outside of Core server,
		so just have no-op implementation.
	*/
	return Lambda(Expressions::Literal { Lambda(Expressions::Literal { ReturnProc { Void() } }) });
}

OpaqueConstructorFunc OpaqueConstructorFuncExportImpl::GenerateConstructorFunction
(
	OpaqueClassPrivate<void> classPrivate,
	ConstructorInfo constructorInfo,
	Function implementation
)
{
	auto constructorFuncData =
		OpaqueConstructorFuncData
		(
			move(constructorInfo),
			move(implementation)
		);

	return classPrivate.CreateOpaqueConstructorFunc(move(constructorFuncData));
}
