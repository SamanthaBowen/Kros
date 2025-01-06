#include "RuntimeFactory.hpp"

#include <Kros/Core/detail/symbols.hpp>
#include <Kros/Core/Contexts/Context.hpp>

using namespace std;
using namespace Kros::Core;

// TODO:
/*
Symbol RuntimeFactory::symbol()
{
	return detail::symbols::RuntimeFactory::symbol();
}

OpaqueClass RuntimeFactory::symbolic_type()
{
	static const OpaqueClass gSymbolicType = OpaqueClass::Export<RuntimeFactory>();

	return gSymbolicType;
}
*/

RuntimeFactory::RuntimeFactory(RuntimeFactoryInputType setupType) :
	mSetupType(move(setupType))
{
}

shared_ptr<Runtime> RuntimeFactory::CreateRuntime(const RuntimeSetup& obj)
{
	if (mSetupType.Contains(obj))
		return CreateRuntimeImpl(obj);
	else
		throw invalid_argument("Wrong runtime type.");
}
