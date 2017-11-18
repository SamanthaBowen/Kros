#include "RemoteObject.hpp"

#include "Runtime.hpp"
#include "Unicorn/Core/Symbolic/Expressions/Free.hpp"

using namespace std;
using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::Expressions;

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
