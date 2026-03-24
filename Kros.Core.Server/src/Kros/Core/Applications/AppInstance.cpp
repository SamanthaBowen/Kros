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

#include "AppInstance.hpp"

#include <Kros/Core/detail/symbols.hpp>

#include "Kros/Core/Domain.hpp"
#include "Kros/Core/detail/ContextScope.hpp"
#include "Kros/Core/Contexts/Context.hpp"
#include "Kros/Core/Symbolic/Opaques/detail/OpaqueManager.hpp"
#include "Kros/Core/Symbolic/Opaques/detail/OpaqueStubImpl.hpp"

#include "Application.hpp"
#include "detail/AppInstanceInitializationContext.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

Symbol AppInstance::symbol()
{
	return detail::symbols::AppInstance::symbol();
}

OpaqueClass AppInstance::symbolic_type()
{
	static const OpaqueClass gSymbolicType = OpaqueClass::Export<AppInstance>();

	return gSymbolicType;
}

shared_ptr<AppInstance> AppInstance::GetCurrent()
{
	if (const auto context = Context::GetCurrent())
		return context->GetAppInstance();
	else
		return nullptr;
}

AppInstance::AppInstance(shared_ptr<Domain> domain, shared_ptr<Application> application) :
	Opaque(symbolic_type()),
	mDomain(move(domain)),
	mApplication(move(application))
{
	auto namedOpaqueProcFuncSymbols = mApplication->GetInstanceNamedOpaqueProcFuncSymbols();
	mNamedOpaqueProcFuncExpectations.reserve(namedOpaqueProcFuncSymbols.size());

	for (const auto& namedOpaqueProcFuncSymbol : namedOpaqueProcFuncSymbols)
	{
		mNamedOpaqueProcFuncExpectations.emplace
		(
			piecewise_construct,
			forward_as_tuple(namedOpaqueProcFuncSymbol),
			forward_as_tuple()
		);
	}
}

AppInstance::~AppInstance()
{
	for (auto& namedOpaqueProcFuncExpectationBySymbol : mNamedOpaqueProcFuncExpectations)
	{
		auto& expectation = namedOpaqueProcFuncExpectationBySymbol.second;

		if (!expectation.ValueSet)
			expectation.Promise.set_exception(make_exception_ptr(logic_error("App Instance Named Opaque Proc Func was never defined.")));
	}
}

void AppInstance::Initialize()
{
	ContextScope ctx { make_shared<AppInstanceInitializationContext>(static_pointer_cast<AppInstance>(shared_from_this())) };

	mInitialRuntime = mDomain->CreateRuntime(mApplication->GetInitialRuntimeSetup());
}

shared_ptr<Domain> AppInstance::GetDomain() const
{
	return mDomain;
}

shared_ptr<Application> AppInstance::GetApplication() const
{
	return mApplication;
}

shared_ptr<Runtime> AppInstance::GetInitialRuntime() const
{
	return mInitialRuntime;
}

OpaqueId AppInstance::UseOpaqueStub(OpaqueStub opaqueStub)
{
	const auto id = opaqueStub.GetId();
	mOpaqueStubsUsing.emplace(id, move(opaqueStub));
	return id;
}

OpaqueId AppInstance::UseOpaque(OpaqueAccess opaqueAccess)
{
	const auto id = UseOpaqueStub(opaqueAccess.GetStub());
	mOpaqueAccessesUsing.emplace(id, move(opaqueAccess));
	return id;
}

bool AppInstance::GetHasUsedOpaqueStub(OpaqueId id)
{
	return mOpaqueStubsUsing.count(id);
}

OpaqueStub AppInstance::GetUsedOpaqueStub(OpaqueId id)
{
	return mOpaqueStubsUsing.at(id);
}

OpaqueAccess AppInstance::GetUsedOpaque(OpaqueId id)
{
	auto iter = mOpaqueAccessesUsing.find(id);

	if (iter != mOpaqueAccessesUsing.end())
		return iter->second;
	else
		return mOpaqueStubsProviding.at(id).mImpl->UseProvision();
}

void AppInstance::ReleaseOpaqueStub(OpaqueId id)
{
	mOpaqueStubsUsing.erase(id);
}

void AppInstance::ReleaseOpaqueAccess(OpaqueId id)
{
	mOpaqueAccessesUsing.erase(id);
}

future<OpaqueProcFunc> AppInstance::GetNamedOpaqueProcFunc(Symbol symbol)
{
	return mNamedOpaqueProcFuncExpectations.at(symbol).Promise.get_future();
}

void AppInstance::NameOpaqueProcFunc(OpaqueProcFunc opaqueProcFunc, Symbol symbol)
{
	mNamedOpaqueProcFuncExpectations.at(symbol).ValueSet = true;
	mNamedOpaqueProcFuncExpectations.at(symbol).Promise.set_value(move(opaqueProcFunc));
}
