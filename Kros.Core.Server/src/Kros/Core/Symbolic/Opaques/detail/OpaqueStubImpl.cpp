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

#include "OpaqueStubImpl.hpp"

#include <map>
#include <mutex>
#include <unordered_map>
#include <random>
#include <boost/interprocess/mapped_region.hpp>
#include <boost/range/adaptor/reversed.hpp>

#include <Kros/Core/Symbolic/Procedure.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueClassInfo.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueConstructor.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueConcreteConstructor.hpp>
#include "Kros/Core/Symbolic/Opaques/detail/OpaqueConstructorFuncImpl.hpp"
#include "Kros/Core/Symbolic/Opaques/detail/OpaqueClassImpl.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Expressions;

namespace
{
	unordered_map<OpaqueId, OpaqueStubImpl*> gOpaqueStubs;

	uint64_t GetRandomNumber(size_t min, size_t max)
	{
		random_device r;
		uniform_int_distribution<uint64_t> dist { 0, max };

		return dist(r);
	}

	OpaqueId MakeId(const void* ptr)
	{
		static const uint64_t pageSize = boost::interprocess::mapped_region::get_page_size();
		static const uint64_t pageCount = (numeric_limits<uint64_t>::max() / pageSize) + 1;

		static const uint64_t pageIndexOffset = GetRandomNumber(0, pageCount - 1);

		const uint64_t address = uint64_t(ptr);
		const uint64_t pageIndex = address / pageSize;
		const uint64_t offset = address % pageSize;

		return pageSize * ((pageIndex + pageIndexOffset) % pageCount) + offset;
	}
}

OpaqueStub OpaqueStubImpl::Get(OpaqueId id)
{
	return gOpaqueStubs.at(id)->shared_from_this();
}

struct OpaqueStubImpl::CreatingStateImpl
{
	map<OpaqueClass, OpaqueConstructor> ConstructorsByClass;
	set<OpaqueClass> InitializedClasses;

	bool VerifyFullyConstructed(OpaqueClass class_) const
	{
		if (ConstructorsByClass.count(class_))
		{
			for (const auto& directOpaqueBase : class_.GetInfo().DirectOpaqueBases)
			{
				if (!VerifyFullyConstructed(directOpaqueBase))
					return false;
			}

			return true;
		}
		else
			return false;
	}
};

struct OpaqueStubImpl::DestructingStateImpl
{
	set<OpaqueClass> DestructedClasses;
};

struct OpaqueStubImpl::ProvidedStateImpl
{
	bool IsProvided = true;
	bool IsUsed = false;
	mutex Mutex;
	function<OpaqueAccess (OpaqueStub)> UseProvision;
	function<void (OpaqueStub)> ReleaseProvision;

	ProvidedStateImpl(function<OpaqueAccess (OpaqueStub)> useProvision, function<void (OpaqueStub)> releaseProvision) :
		UseProvision(move(useProvision)),
		ReleaseProvision(move(releaseProvision))
	{
	}
};

OpaqueStubImpl::CreatingState::CreatingState() :
	Impl(make_unique<CreatingStateImpl>())
{
}

OpaqueStubImpl::DestructingState::DestructingState() :
	Impl(make_unique<DestructingStateImpl>())
{
}

OpaqueStubImpl::ProvidedState::ProvidedState(function<OpaqueAccess (OpaqueStub)> useProvision, function<void (OpaqueStub)> releaseProvision) :
	Impl(make_unique<ProvidedStateImpl>(move(useProvision), move(releaseProvision)))
{
}

OpaqueStubImpl::OpaqueStubImpl(OpaqueClass class_) :
	mId(MakeId(this)),
	mClass(move(class_))
{
	gOpaqueStubs.emplace(GetId(), this);
}

OpaqueStubImpl::OpaqueStubImpl(Opaque::uninitialized_class_t class_) :
	mId(MakeId(this)),
	mClass(nullptr),
	mState(CreatingState())
{
	gOpaqueStubs.emplace(GetId(), this);
}

OpaqueStubImpl::OpaqueStubImpl(OpaqueClass class_, function<OpaqueAccess (OpaqueStub)> useProvision, function<void (OpaqueStub)> releaseProvision) :
	mId(MakeId(this)),
	mClass(move(class_)),
	mState(ProvidedState(move(useProvision), move(releaseProvision)))
{
	gOpaqueStubs.emplace(GetId(), this);
}

OpaqueStubImpl::~OpaqueStubImpl()
{
	gOpaqueStubs.erase(GetId());
}

const OpaqueClass& OpaqueStubImpl::GetClass() const
{
	return mClass;
}

namespace
{
	Object CurriedApplyAndInvoke(Procedure proc)
	{
		return proc.Invoke();
	}

	Object CurriedApplyAndInvoke(Object proc)
	{
		return CurriedApplyAndInvoke(object_cast<Procedure>(proc));
	}

	template <typename T0, typename... TRemaining>
	Object CurriedApplyAndInvoke(Function procFunc, T0&& arg0, TRemaining&&... argsRemaining)
	{
		auto result = procFunc.Apply(std::forward<T0>(arg0));
		return CurriedApplyAndInvoke(std::move(result), std::forward<TRemaining>(argsRemaining)...);
	}

	template <typename T0, typename... TRemaining>
	Object CurriedApplyAndInvoke(Object procFunc, T0&& arg0, TRemaining&&... argsRemaining)
	{
		return CurriedApplyAndInvoke(object_cast<Function>(procFunc), std::forward<T0>(arg0), std::forward<TRemaining>(argsRemaining)...);
	}
}

void OpaqueStubImpl::Construct(OpaqueConcreteConstructor constructor)
{
	// TODO: Assert empty but not-null creation state.

	const auto creatingStateImpl = get<CreatingState>(mState).Impl.get();

	auto constructorFunction = constructor.GetFunction();
	auto constructorArgument = move(constructor.Argument);

	auto class_ = constructorFunction.mImpl->GetConstructedClass();
	const auto& constructorFuncImplementation = constructorFunction.mImpl->GetImplementation();
	constructorFuncImplementation(shared_from_this(), move(constructorArgument));

	creatingStateImpl->ConstructorsByClass.emplace(move(class_), move(constructor));

	if (!creatingStateImpl->VerifyFullyConstructed(class_))
		throw logic_error("missingbaseconstructor");
}

void OpaqueStubImpl::ConstructBase(OpaqueConstructor constructor)
{
	const auto creatingStateImpl = get<CreatingState>(mState).Impl.get();

	auto class_ = constructor.Function.mImpl->GetConstructedClass();
	auto constructorByClassIter = creatingStateImpl->ConstructorsByClass.find(class_);
	if (constructorByClassIter != creatingStateImpl->ConstructorsByClass.end())
	{
		// We haven't constructed for the base yet, so invoke the base constructor.
		const auto& constructorFuncImplementation = constructor.Function.mImpl->GetImplementation();
		constructorFuncImplementation(shared_from_this(), constructor.Argument);
		creatingStateImpl->ConstructorsByClass.emplace(move(class_), move(constructor));
	}
	else if (constructorByClassIter->second != constructor)
	{
		// We already constructed with a different base constructor.
		// TODO: Custom Exception Type
		throw logic_error("conflictingbaseconstructor");
	}
}

namespace
{
	bool IsTrivial(const Expression& expression);

	struct IsTrivialLambdaVisitor
	{
		bool operator ()(const Access& expr) { return IsTrivial(*expr.Container); }
		bool operator ()(const Apply& expr) { return IsTrivial(*expr.Function) and IsTrivial(*expr.Argument); }
		bool operator ()(const Invoke& expr) { return IsTrivial(*expr.Procedure); }
		bool operator ()(const Literal& expr) { return true; }
		bool operator ()(const Placeholder& expr) { return false; }
		bool operator ()(const ComposeLambda& expr) { return IsTrivial(*expr.Body); }

		bool operator ()(const ComposeList& expr)
		{
			for (auto& item : expr.Items)
			{
				if (!IsTrivial(*item))
					return false;
			}

			return true;
		}

		bool operator ()(const ComposeStruct& expr)
		{
			for (auto& memberOverride : expr.MemberOverrides)
			{
				if (!IsTrivial(*memberOverride.second))
					return false;
			}

			return true;
		}
	};

	bool IsTrivial(const Expression& expression)
	{
		return visit(IsTrivialLambdaVisitor(), expression);
	}

	optional<Procedure> TryGetTrivial(Function function)
	{
		if (auto lambda = get_if<Lambda>(&function))
		{
			if (IsTrivial(lambda->Body))
				return object_cast<Procedure>(ThisContext::Evaluate(lambda->Body));
			else
				return nullopt;
		}
		else
			return nullopt;
	}
}

void OpaqueStubImpl::Initialize(shared_ptr<Opaque> constructed)
{
	auto& creatingStateImpl = get<CreatingState>(mState).Impl;

	for (const auto& class_ : mClass.mImpl->GetInitializationOrder())
	{
		const auto& initializer = class_.mImpl->GetInitializer();

		if (constructed)
			CurriedApplyAndInvoke(initializer, constructed);
		else
		{
			if (auto trivialInitializerProcedure = TryGetTrivial(initializer))
				trivialInitializerProcedure->Invoke();
			else
				throw logic_error("C++-style construction for this Opaque Class must defer Initialization until after shared_ptr ownership is established.");
		}

		creatingStateImpl->InitializedClasses.insert(class_);
	}

	creatingStateImpl = nullptr;
}

void OpaqueStubImpl::ReleaseOpaque()
{
	if (get_if<CreatingState>(&mState))
		Destruct();
	else if (get_if<ProvidedState>(&mState))
		ReleaseProvision();
}

void OpaqueStubImpl::Destruct()
{
	mState = DestructingState();
	auto& destructingStateImpl = get<DestructingState>(mState).Impl;

	for (const auto& class_ : boost::adaptors::reverse(mClass.mImpl->GetInitializationOrder()))
	{
		CurriedApplyAndInvoke(class_.mImpl->GetDestructor(), (OpaqueStub)shared_from_this());
		destructingStateImpl->DestructedClasses.insert(class_);
	}

	destructingStateImpl = nullptr;
}

bool OpaqueStubImpl::GetIsConstructed(OpaqueClass class_) const
{
	if (const auto creatingState = get_if<CreatingState>(&mState))
	{
		if (const auto& creatingStateImpl = creatingState->Impl)
			return creatingStateImpl->ConstructorsByClass.count(class_);
		else
			return GetClass().SubtypeOf(class_);
	}
	else if (const auto providedState = get_if<ProvidedState>(&mState))
	{
		if (const auto& providedStateImpl = providedState->Impl)
		{
			if (providedStateImpl->IsProvided or providedStateImpl->IsUsed)
				return GetClass().SubtypeOf(class_);
			else
				return false;
		}
		else
			return false;
	}
	else
		return false;
}

OpaqueConstructor OpaqueStubImpl::GetConstructor(OpaqueClass class_) const
{
	if (const auto creatingState = get_if<CreatingState>(&mState))
	{
		if (const auto& creatingStateImpl = creatingState->Impl)
			return creatingStateImpl->ConstructorsByClass.at(move(class_));
	}

	throw logic_error("Can not get constructor used on Opaque object once initialization is complete.");
}

bool OpaqueStubImpl::GetIsInitialized() const
{
	if (const auto creatingState = get_if<CreatingState>(&mState))
	{
		if (const auto& creatingStateImpl = creatingState->Impl)
			return creatingStateImpl->InitializedClasses.count(GetClass());
		else
			return true;
	}
	else if (const auto providedState = get_if<ProvidedState>(&mState))
	{
		if (const auto& providedStateImpl = providedState->Impl)
			return providedStateImpl->IsProvided or providedStateImpl->IsUsed;
		else
			return false;
	}
	else
		return false;
}

bool OpaqueStubImpl::GetIsInitialized(OpaqueClass class_) const
{
	if (const auto creatingState = get_if<CreatingState>(&mState))
	{
		if (const auto& creatingStateImpl = creatingState->Impl)
			return creatingStateImpl->InitializedClasses.count(class_);
		else
			return GetClass().SubtypeOf(class_);
	}
	else if (const auto providedState = get_if<ProvidedState>(&mState))
	{
		if (const auto& providedStateImpl = providedState->Impl)
		{
			if (providedStateImpl->IsProvided or providedStateImpl->IsUsed)
				return GetClass().SubtypeOf(class_);
			else
				return false;
		}
		else
			return false;
	}
	else
		return false;
}

bool OpaqueStubImpl::GetIsProvidable() const
{
	return get_if<ProvidedState>(&mState);
}

bool OpaqueStubImpl::GetIsProvisionUsed() const
{
	if (const auto providedState = get_if<ProvidedState>(&mState))
	{
		const auto& providedStateImpl = providedState->Impl;

		return providedStateImpl->IsUsed;
	}
	else
		return false;
}

OpaqueAccess OpaqueStubImpl::UseProvision()
{
	if (const auto providedState = get_if<ProvidedState>(&mState))
	{
		const auto& providedStateImpl = providedState->Impl;

		if (providedStateImpl->IsProvided or providedStateImpl->IsUsed)
		{
			unique_lock lk { providedStateImpl->Mutex };

			if (providedStateImpl->IsUsed)
				return Opaque::Get(mId);
			else
			{
				providedStateImpl->IsUsed = true;
				return providedStateImpl->UseProvision(shared_from_this());
			}
		}
		else
			throw logic_error("Invalid Providable Opaque usage.");
	}

	throw logic_error("Opaque is not Providable.");
}

void OpaqueStubImpl::ReleaseProvision()
{
	if (const auto providedState = get_if<ProvidedState>(&mState))
	{
		const auto& providedStateImpl = providedState->Impl;

		if (providedStateImpl->IsUsed)
		{
			providedStateImpl->IsUsed = false;
			providedStateImpl->ReleaseProvision(shared_from_this());
		}
	}

	throw logic_error("Opaque is not Providable.");
}

void OpaqueStubImpl::Unprovide()
{
	if (const auto providedState = get_if<ProvidedState>(&mState))
	{
		const auto& providedStateImpl = providedState->Impl;
		providedStateImpl->IsProvided = false;
	}

	throw logic_error("Opaque is not Providable.");
}
