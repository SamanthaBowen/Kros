#include "RemoteObject.hpp"

#include "Runtime.hpp"
#include "Kros/Core/Symbolic/Expressions/Free.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::Symbolic;
using namespace Kros::Core::Symbolic::Expressions;

RemoteObject::RemoteObject() :
	mRef(uint64_t(this))
{
	// TODO: How are RemoteObjects constructed?
}

RemoteObject::~RemoteObject()
{
	// TODO: How are RemoteObjects destructed?

	for (auto &&host : mHosts)
	{
		// TODO: Move to RemoteObjectManager::Unhost?
		SymbolicObject result;
		host->TryLocalEvaluateImpl(Free(mRef), result);

		host->GetDomain()->mRemoteObjects.Unhost(mRef);
	}
}
