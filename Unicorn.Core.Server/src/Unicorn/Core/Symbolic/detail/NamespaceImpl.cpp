#include "NamespaceImpl.hpp"

#include "Unicorn/Core/System.hpp"
#include "Unicorn/Core/Symbolic/Expressions/Root.hpp"

using namespace std;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::detail;
using namespace Unicorn::Core::Symbolic::Expressions;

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
