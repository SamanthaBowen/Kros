#include "NamespaceImpl.hpp"

#include "Kros/Core/System.hpp"
#include "Kros/Core/Symbolic/Expressions/Root.hpp"

using namespace std;

using namespace Kros::Core;
using namespace Kros::Core::Symbolic;
using namespace Kros::Core::Symbolic::detail;
using namespace Kros::Core::Symbolic::Expressions;

shared_ptr<NamespaceImpl> NamespaceImpl::GetRootNamespace()
{
	static NamespaceImpl sRootNamespace = NamespaceImpl(Root(), System::GetCurrentSystemLocalRuntime());
	static shared_ptr<NamespaceImpl> sRootNamespacePtr = shared_ptr<NamespaceImpl>(&sRootNamespace, [](auto) {});

	return sRootNamespacePtr;
}

shared_ptr<NamespaceImpl> NamespaceImpl::GetNamespace(const Expression &identifier)
{
	// TODO: Implement.
}

NamespaceImpl::NamespaceImpl(const Expression &identifier, shared_ptr<Runtime> &&runtime) :
	UniqueImpl(move(runtime)),
	mIdentifier(identifier)
{
}

NamespaceImpl::~NamespaceImpl()
{
	// TODO: Implement.
}
