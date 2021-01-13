#include "RemoteObjectManager.hpp"

#include "Unicorn/Core/Context.hpp"
#include "Unicorn/Core/Symbolic/detail/NamespaceImpl.hpp"
#include "Unicorn/Core/Symbolic/detail/RemoteFunctionImpl.hpp"
#include "Unicorn/Core/Symbolic/detail/RemoteProcedureImpl.hpp"
#include "Unicorn/Core/Symbolic/Common/Standard.Boxes.hpp"

using namespace std;

using namespace Unicorn::Core;
using namespace Unicorn::Core::detail;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::detail;

RemoteObjectManager &RemoteObjectManager::GetInstance()
{
	static RemoteObjectManager sInstance;

	return sInstance;
}

RemoteObjectManager::RemoteObjectManager() :
	mPseudoClassNamespace(CurrentContext::Evaluate<Namespace>(Common::Standard::Namespace::expression())),
	mPseudoClassFunction
	(
		CurrentContext::Evaluate<Namespace>
		(
			Common::Standard::Function::Apply
			(
				Common::Standard::Boxes::Nothing::expression(),
				Common::Standard::Object::expression()
			)
		)
	),
	mPseudoClassProcedure
	(
		CurrentContext::Evaluate<Namespace>
		(
			Common::Standard::Procedure::Apply
			(
				Common::Standard::Object::expression()
			)
		)
	)
{
}

RemoteReference RemoteObjectManager::GetReference(const shared_ptr<RemoteObject> &object)
{
	return object->Unicorn__mReference;
}

RemoteReference RemoteObjectManager::Allocate(const Namespace &class_)
{
	// TODO: Implement
}

Namespace RemoteObjectManager::GetPseudoClass(PseudoClass pseudoClass)
{
	switch (pseudoClass)
	{
		case PseudoClass::NamespaceImpl:
			return mPseudoClassNamespace;
		case PseudoClass::FunctionImpl:
			return mPseudoClassFunction;
		case PseudoClass::ProcedureImpl:
			return mPseudoClassProcedure;
	}

	throw logic_error("Internal Unicorn Error: Invalid Enum Value");
}

shared_ptr<RemoteObject> RemoteObjectManager::Use(RemoteReference reference)
{
	// TODO: Shared Lock

	if (mUsingObjects.count(reference) > 0)
	{
		if (auto object = mUsingObjects.at(reference).lock())
			return object;
	}

	{
		// TODO: Unique Lock

		/* TODO: Create wrapper.

			Class class_ = eval(tmp(reference).class);
			mUsingObjects.emplace(reference, class_(reference));
			return mUsingObjects.at(reference);
		*/

		throw logic_error("Internal Unicorn Error: Creating new wrappers not yet implemented.");
	}
}

void RemoteObjectManager::Unuse(RemoteReference reference)
{
	// TODO: eval(free(reference)!)
}

RemoteReference RemoteObjectManager::GetNamespaceReference(const Expressions::Expression &identifier)
{
	// TODO: Implement.
}

shared_ptr<NamespaceImpl> RemoteObjectManager::UseNamespace(RemoteReference reference)
{
	// TODO: Shared Lock

	if (mUsingObjects.count(reference) > 0)
	{
		if (auto object = mUsingObjects.at(reference).lock())
			return std::static_pointer_cast<NamespaceImpl>(object);
	}

	{
		// TODO: Unique Lock

		auto obj = std::shared_ptr<NamespaceImpl>(new NamespaceImpl(reference));
		mUsingObjects.emplace(reference, obj);
		return obj;
	}
}

std::shared_ptr<FunctionImpl> RemoteObjectManager::UseFunction(RemoteReference reference)
{
	// TODO: Shared Lock

	if (mUsingObjects.count(reference) > 0)
	{
		if (auto object = mUsingObjects.at(reference).lock())
			return std::static_pointer_cast<FunctionImpl>(object);
	}

	{
		// TODO: Unique Lock

		auto obj = std::shared_ptr<RemoteFunctionImpl>(new RemoteFunctionImpl(reference));
		mUsingObjects.emplace(reference, obj);
		return obj;
	}
}

std::shared_ptr<ProcedureImpl> RemoteObjectManager::UseProcedure(RemoteReference reference)
{
	// TODO: Shared Lock

	if (mUsingObjects.count(reference) > 0)
	{
		if (auto object = mUsingObjects.at(reference).lock())
			return std::static_pointer_cast<ProcedureImpl>(object);
	}

	{
		// TODO: Unique Lock

		auto obj = std::shared_ptr<RemoteProcedureImpl>(new RemoteProcedureImpl(reference));
		mUsingObjects.emplace(reference, obj);
		return obj;
	}
}

RemoteReference RemoteObjectManager::Host(const shared_ptr<RemoteObject> &object)
{
	auto reference = GetReference(object);

	/* TODO: If hosted by this, host it.
		if (obj hosted by this)
			mRemotelyUsedObjects.insert(reference, object);
	*/

	return reference;
}
