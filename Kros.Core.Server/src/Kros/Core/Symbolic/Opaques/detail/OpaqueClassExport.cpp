#include "OpaqueClassExport.hpp"

#include <Kros/Core/Symbolic/IntrinsicProcs.hpp>
#include <Kros/Core/Symbolic/Lambda.hpp>
#include <Kros/Core/Symbolic/Void.hpp>
#include <Kros/Core/Symbolic/Expressions/Literal.hpp>

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

namespace
{
	// _opaqueclass->void!
	Function GenerateTrivialInitializer()
	{
		return Lambda(Expressions::Literal { ReturnProc { Void() } });
	}

	// opaquestubof(_opaqueclass)->nothing->void!
	Function GenerateTrivialStandardConstructorFunctionImplementation()
	{
		/*
			Server-side construction is already handled just by creation, and Core server stuff will never have bases outside of Core server,
			so just have no-op implementation.
		*/
		return Lambda(Expressions::Literal { Lambda(Expressions::Literal { ReturnProc { Void() } }) });
	}

	// opaquestubof(_opaqueclass)->void!
	Function GenerateDestructor()
	{
		// Symbolic server already destructs, so we can just use a no-op.
		return Lambda(Expressions::Literal { ReturnProc { Void() } });
	}

	Function Detrivialize(variant<TrivialImplementation, Function> function, Function(*generateTrivial)())
	{
		if (auto functionNontrivial = get_if<Function>(&function))
			return move(*functionNontrivial);
		else
			return generateTrivial();
	}

	Function Detrivialize(variant<TrivialImplementation, OpaqueProcFunc> function, Function(*generateTrivial)())
	{
		if (auto functionNontrivial = get_if<OpaqueProcFunc>(&function))
			return move(*functionNontrivial);
		else
			return generateTrivial();
	}
}

optional<OpaqueConstructorFunc> OpaqueClassExportImpl::GenerateConstructorFunction
(
	OpaqueClassPrivate<void> classPrivate,
	ConstructorInfo constructorInfo,
	variant<TrivialImplementation, Function> implementation
)
{
	auto constructorFuncData =
		OpaqueConstructorFuncData
		(
			move(constructorInfo),
			Detrivialize(move(implementation), &GenerateTrivialStandardConstructorFunctionImplementation)
		);

	return classPrivate.CreateOpaqueConstructorFunc(move(constructorFuncData));
}

OpaqueClassInit OpaqueClassExportImpl::GenerateInit
(
	variant<TrivialImplementation, OpaqueProcFunc> initializer,
	optional<OpaqueConstructorFunc> standardConstructorFunction
)
{
	return
		OpaqueClassInit
		(
			Detrivialize(move(initializer), &GenerateTrivialInitializer),
			move(standardConstructorFunction),
			GenerateDestructor()
		);
}
