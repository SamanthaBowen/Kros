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

#include "Runtime.hpp"

#include <Kros/Core/detail/symbols.hpp>
#include <Kros/Core/Contexts/Context.hpp>
#include <Kros/Core/Symbolic/Opaques/detail/OpaqueProcFuncImpl.hpp>
#include <Kros/Core/Symbolic/Opaques/detail/OpaqueStubImpl.hpp>

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

Symbol Runtime::symbol()
{
	return detail::symbols::Runtime::symbol();
}

OpaqueClass Runtime::symbolic_type()
{
	static const OpaqueClass gSymbolicType = OpaqueClass::Export<Runtime>();

	return gSymbolicType;
}

Runtime::Runtime() :
	Opaque(symbolic_type()),
	mAppInstance(Context::GetCurrent()->GetAppInstance())
{
	if (GetAppInstance() == nullptr)
		throw logic_error("Runtime created outside an App Instance.");
}

shared_ptr<AppInstance> Runtime::GetAppInstance()
{
	return mAppInstance;
}

shared_ptr<EntryContext> Runtime::GetEntryContext()
{
	if (!mEntryContext)
		mEntryContext = make_shared<EntryContext>(static_pointer_cast<Runtime>(shared_from_this()));

	return mEntryContext;
}

void Runtime::NameAppInstanceOpaqueProcFunc(OpaqueProcFunc opaqueProcFunc, Symbol symbol)
{
	GetAppInstance()->NameOpaqueProcFunc(move(opaqueProcFunc), move(symbol));
}

OpaqueProcFunc Runtime::CreateProvidedOpaqueProcFunc(OpaqueProcFunc::SelfReferentialTag_t tag, std::function<Object (OpaqueProc)> implementation)
{
	auto stubImpl =
		shared_ptr<OpaqueStubImpl>
		(
			new OpaqueStubImpl
			(
				OpaqueProcFunc::symbolic_type(),
				[implementation { move(implementation) }](OpaqueStub stub) -> OpaqueAccess
				{
					return shared_ptr<OpaqueProcFuncImpl>(new OpaqueProcFuncImpl(move(stub), OpaqueProcFuncImpl::SelfReferentialTag, implementation));
				},
				[runtimeWp { weak_ptr(static_pointer_cast<Runtime>(shared_from_this())) }](OpaqueStub stub)
				{
					if (auto runtime = runtimeWp.lock())
						runtime->ReleaseProvidedOpaque(stub);
				}
			)
		);

	return OpaqueProcFunc(stubImpl->UseProvision().GetOpaque());
}
