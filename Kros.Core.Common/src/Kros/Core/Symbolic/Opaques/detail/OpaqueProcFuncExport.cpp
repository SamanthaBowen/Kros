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

#include "OpaqueProcFuncExport.hpp"

#include "Kros/Core/Symbolic/Opaques/OpaqueProcFunc.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Expressions;

Function OpaqueProcFuncExportImplBase::CurryProcFunc(OpaqueProcFunc tupleUncurried, size_t argsCount)
{
	vector<value_ptr<Expression>> placeholders;
	placeholders.reserve(argsCount);

	for (size_t i = 0; i < argsCount; ++i)
		placeholders.push_back(Placeholder(i));

	ComposeList composeList { placeholders };
	Expression body = Apply { Literal { move(tupleUncurried) }, composeList };

	for (size_t i = argsCount - 1; 0 < i; --i)
		body = ComposeLambda { Placeholder(i), move(body) };

	return Lambda(Placeholder(0), move(body));
}
