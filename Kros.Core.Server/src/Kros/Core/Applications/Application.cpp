#include "Application.hpp"

#include <Kros/Core/detail/symbols.hpp>

#include "Kros/Core/Domain.hpp"

using namespace std;
using namespace Kros::Core;

Symbol Application::symbol()
{
	return detail::symbols::Application::symbol();
}

OpaqueClass Application::symbolic_type()
{
	static const OpaqueClass gSymbolicType = OpaqueClass::Export<Application>();

	return gSymbolicType;
}

Application::Application(Utils::poly_any<RuntimeSetup> initialRuntimeSetup) :
	Application({}, std::move(initialRuntimeSetup))
{
}

Application::Application
(
	std::unordered_set<Symbol> instanceNamedOpaqueProcFuncSymbols,
	Utils::poly_any<RuntimeSetup> initialRuntimeSetup
) :
	Opaque(symbolic_type()),
	mInstanceNamedOpaqueProcFuncSymbols(std::move(instanceNamedOpaqueProcFuncSymbols)),
	mInitialRuntimeSetup(std::move(initialRuntimeSetup))
{
}

shared_ptr<AppInstance> Application::CreateAppInstance()
{
	return Domain::GetCurrent()->CreateAppInstance(static_pointer_cast<Application>(shared_from_this()));
}

future<OpaqueProcFunc> Application::GetInstanceNamedOpaqueProcFunc(Symbol symbol)
{
	return CreateAppInstance()->GetNamedOpaqueProcFunc(symbol);
}
