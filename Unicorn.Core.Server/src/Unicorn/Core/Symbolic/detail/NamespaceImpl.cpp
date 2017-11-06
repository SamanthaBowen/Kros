#include "NamespaceImpl.hpp"

#include "Unicorn/Core/System.hpp"

using namespace std;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::detail;

shared_ptr<NamespaceImpl> NamespaceImpl::GetRootNamespace()
{
	static NamespaceImpl sRootNamespace = NamespaceImpl(System::GetCurrentSystemLocalRuntime(), 0);
	static shared_ptr<NamespaceImpl> sRootNamespacePtr = shared_ptr<NamespaceImpl>(&sRootNamespace, [](auto) {});

	return sRootNamespacePtr;
}
