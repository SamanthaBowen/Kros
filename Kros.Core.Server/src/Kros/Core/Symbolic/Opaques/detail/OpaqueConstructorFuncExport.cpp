#include "OpaqueConstructorFuncExport.hpp"

#include <Kros/Core/Symbolic/IntrinsicProcs.hpp>
#include <Kros/Core/Symbolic/Lambda.hpp>
#include <Kros/Core/Symbolic/Void.hpp>
#include <Kros/Core/Symbolic/Expressions/Literal.hpp>

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

static Function OpaqueConstructorFuncExportImpl::GenerateTrivialConstructorFunctionImplementation()
{
	/*
		Server-side construction is already handled just by creation, and Core server stuff will never have bases outside of Core server,
		so just have no-op implementation.
	*/
	return Lambda(Expressions::Literal { Lambda(Expressions::Literal { ReturnProc { Void() } }) });
}

OpaqueConstructorFunc OpaqueConstructorFuncExportImpl::GenerateConstructorFunction
(
	OpaqueClassPrivate classPrivate,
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
