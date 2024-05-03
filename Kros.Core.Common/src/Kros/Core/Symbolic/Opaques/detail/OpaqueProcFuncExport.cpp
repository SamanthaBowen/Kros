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
