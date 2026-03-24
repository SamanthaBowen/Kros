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

#include "OpaqueClassImpl.hpp"

#include "Kros/Core/Symbolic/IntrinsicProcs.hpp"
#include "Kros/Core/Symbolic/Lambda.hpp"
#include "Kros/Core/Symbolic/Procedure.hpp"
#include "Kros/Core/Symbolic/Void.hpp"
#include "Kros/Core/Symbolic/Expressions/Literal.hpp"
#include "Kros/Core/Symbolic/Opaques/OpaqueClass.hpp"
#include "Kros/Core/Symbolic/Opaques/OpaqueClassPrivate.hpp"
#include "Kros/Core/Symbolic/Opaques/OpaqueConstructorFuncData.hpp"

#include "OpaqueStubImpl.hpp"
#include "OpaqueClassPrivateImpl.hpp"
#include "OpaqueProcFuncImpl.hpp"
#include "OpaqueConstructorFuncImpl.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Expressions;

namespace
{
	OpaqueClassCreation GenerateBootstrapCreation(OpaqueClassInfo info)
	{
		// privateaccess(opaqueclass)->opaqueclassinit(_opaqueclass)!
		// TODO: Set Class Initializer to _privateaccess -> throw(SomeError).
		// HACK: Since we don't have strict type checking yet, let's just fill with with a simple function.
		auto classInitializer = Lambda(Literal { Void() });

		return OpaqueClassCreation { move(info), move(classInitializer) };
	}
}

OpaqueClassImpl::BootstrappedClasses OpaqueClassImpl::GenerateBootstrappedClasses()
{
	// Create uninitialized class for OpaqueClass.
	auto opaqueClassClassInfo = OpaqueClassInfo(set<variant<OpaqueClass, ConceptClass>> {});
	auto opaqueClass = shared_ptr<OpaqueClassImpl>(new OpaqueClassImpl(Opaque::uninitialized_class, GenerateBootstrapCreation(move(opaqueClassClassInfo))));
	opaqueClass->mStub.mImpl->mClass = opaqueClass;

	// Create and initialize class for OpaqueProcFunc.
	auto opaqueProcFuncClassInfo = OpaqueClassInfo(set<variant<OpaqueClass, ConceptClass>> {});
	auto opaqueProcFunc = shared_ptr<OpaqueClassImpl>(new OpaqueClassImpl(Opaque::uninitialized_class, GenerateBootstrapCreation(move(opaqueProcFuncClassInfo))));
	{
		opaqueProcFunc->mStub.mImpl->mClass = opaqueClass;

		// Construction and destruction are already handled server-side, so just no-op.
		opaqueProcFunc->mInitOrClassInitializer =
			OpaqueClassInit
			{
				Lambda(Literal { ReturnProc { Void() } }),
				nullopt, // TODO: Support constructor.
				Lambda(Literal { ReturnProc { Void() } })
			};
	}

	// Create and initialize class for OpaqueConstructorFunc.
	auto opaqueConstructorFuncClassInfo = OpaqueClassInfo(set<variant<OpaqueClass, ConceptClass>> {});
	auto opaqueConstructorFunc = shared_ptr<OpaqueClassImpl>(new OpaqueClassImpl(Opaque::uninitialized_class, GenerateBootstrapCreation(move(opaqueConstructorFuncClassInfo))));
	{
		opaqueConstructorFunc->mStub.mImpl->mClass = opaqueClass;

		// Construction and destruction are already handled server-side, so just no-op.
		opaqueConstructorFunc->mInitOrClassInitializer =
			OpaqueClassInit
			{
				Lambda(Literal { ReturnProc { Void() } }),
				nullopt, // TODO: Support constructor.
				Lambda(Literal { ReturnProc { Void() } })
			};
	}

	// Initialize class for OpaqueClass.
	{
		auto opaqueClassConstructorFuncData = OpaqueConstructorFuncData(ConstructorInfo { true, true }, Lambda(Lambda(Literal { ReturnProc { Void() }})));

		// Construction and destruction are already handled server-side, so just no-op.
		opaqueClass->mInitOrClassInitializer =
			OpaqueClassInit
			{
				OpaqueProcFunc
				(
					shared_ptr<OpaqueProcFuncImpl>
					(
						new OpaqueProcFuncImpl
						(
							opaqueProcFunc,
							[] (const Object& arg) -> Object
							{
								return std::invoke(&OpaqueClassImpl::Initialize, (OpaqueClassImpl &)(arg)), Void();
							}
						)
					)
				),
				OpaqueConstructorFunc
				(
					shared_ptr<OpaqueConstructorFuncImpl>
					(
						new OpaqueConstructorFuncImpl
						(
							opaqueConstructorFunc,
							opaqueClass,
							move(opaqueClassConstructorFuncData)
						)
					)
				),
				Lambda(Literal { ReturnProc { Void() } })
			};
	}

	// Create and initialize class for OpaqueClassPrivate.
	auto opaqueClassPrivateClassInfo = OpaqueClassInfo(set<variant<OpaqueClass, ConceptClass>> {});
	auto opaqueClassPrivate = shared_ptr<OpaqueClassImpl>(new OpaqueClassImpl(Opaque::uninitialized_class, GenerateBootstrapCreation(move(opaqueClassPrivateClassInfo))));
	{
		opaqueClassPrivate->mStub.mImpl->mClass = opaqueClass;

		// Construction and destruction are already handled server-side, so just no-op.
		opaqueClassPrivate->mInitOrClassInitializer =
			OpaqueClassInit
			{
				Lambda(Literal { ReturnProc { Void() } }),
				nullopt, // TODO: Support constructor.
				Lambda(Literal { ReturnProc { Void() } })
			};
	}

	return BootstrappedClasses { move(opaqueClass), move(opaqueProcFunc), move(opaqueConstructorFunc), move(opaqueClassPrivate) };
}

const OpaqueClassImpl::BootstrappedClasses& OpaqueClassImpl::GetBootstrappedClasses()
{
	static BootstrappedClasses bootstrappedClasses = GenerateBootstrappedClasses();

	return bootstrappedClasses;
}

namespace
{
	Object ApplyAndInvoke(Function&& function, Object arg)
	{
		auto procedure = object_cast<Procedure>(move(function).Apply(move(arg)));
		return move(procedure).Invoke();
	}
}

OpaqueClassImpl::OpaqueClassImpl(Opaque::uninitialized_class_t class_, OpaqueClassCreation creation) :
	Opaque(class_),
	mInfo(move(creation.Info)),
	mInitOrClassInitializer(move(creation.ClassInitializer))
{
	Validate();
}

OpaqueClassImpl::OpaqueClassImpl(OpaqueClassCreation creation, DeferredOpaqueInitialization_t tag) :
	Opaque(OpaqueClass::symbolic_type(), move(tag)),
	mInfo(move(creation.Info)),
	mInitOrClassInitializer(move(creation.ClassInitializer))
{
	Validate();
}

void OpaqueClassImpl::Initialize()
{
	auto classInitializer = get<Function>(move(mInitOrClassInitializer));
	mInitOrClassInitializer = object_cast<OpaqueClassInit>(ApplyAndInvoke(move(classInitializer), CreatePrivate()));
}

OpaqueClassPrivate<void> OpaqueClassImpl::CreatePrivate()
{
	return
		shared_ptr<OpaqueClassPrivateImpl>
		(
			new OpaqueClassPrivateImpl(static_pointer_cast<OpaqueClassImpl>(shared_from_this()))
		);
}

bool OpaqueClassImpl::SubtypeOf(const ConceptClass& type) const
{
	for (const auto& directConceptBase : mInfo.DirectConceptBases)
	{
		if (directConceptBase.SubtypeOf(type))
			return true;
	}

	for (const auto& directOpaqueBase : mInfo.DirectOpaqueBases)
	{
		if (directOpaqueBase.mImpl->SubtypeOf(type))
			return true;
	}

	return false;
}

bool OpaqueClassImpl::SubtypeOf(const OpaqueClassImpl* type) const
{
	if (this == type)
		return true;
	else
	{
		for (const auto& directOpaqueBase : mInfo.DirectOpaqueBases)
		{
			if (directOpaqueBase.mImpl->SubtypeOf(type))
				return true;
		}

		return false;
	}
}

const vector<OpaqueClass>& OpaqueClassImpl::GetInitializationOrder()
{
	if (!mInitializationOrder)
	{
		vector<OpaqueClass> order;
		set<OpaqueClass> remainingOpaqueClasses { OpaqueClass(shared_from_this()) };

		while (remainingOpaqueClasses.size())
		{
			vector<OpaqueClass> nextOpaqueClasses;

			for (const auto& remainingOpaqueClass : remainingOpaqueClasses)
			{
				bool isNext = true;

				for (const auto& otherRemainingOpaqueClass : remainingOpaqueClasses)
				{
					if ((remainingOpaqueClass != otherRemainingOpaqueClass) and (otherRemainingOpaqueClass.SubtypeOf(remainingOpaqueClass)))
					{
						isNext = false;
						break;
					}
				}

				if (isNext)
					nextOpaqueClasses.push_back(remainingOpaqueClass);
			}

			if (!nextOpaqueClasses.size())
				throw logic_error("Cyclical inheritance.");

			for (const auto& nextOpaqueClass : nextOpaqueClasses)
			{
				order.push_back(nextOpaqueClass);
				remainingOpaqueClasses.erase(nextOpaqueClass);

				auto nextOpaqueBases = nextOpaqueClass.GetInfo().DirectOpaqueBases;
				remainingOpaqueClasses.insert(nextOpaqueBases.begin(), nextOpaqueBases.end());
			}
		}

		// We built the list backwards, so we need to reverse it so the most base classes go first.
		reverse(order.begin(), order.end());
		mInitializationOrder = order;
	}

	return *mInitializationOrder;
}

void OpaqueClassImpl::Validate()
{
	const auto& info = GetInfo();

	for (const auto &directConceptBase : info.DirectConceptBases)
	{
		if (!directConceptBase.GetIsCompliedBy(info))
			throw logic_error("Opaque Class does not comply with base Concept Class requirements.");
	}
}
