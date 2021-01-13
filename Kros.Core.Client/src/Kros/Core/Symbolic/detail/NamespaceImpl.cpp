#include "NamespaceImpl.hpp"

#include "Unicorn/Core/Context.hpp"
#include "Unicorn/Core/detail/RemoteObjectManager.hpp"
#include "Unicorn/Core/Symbolic/Expressions/Access.hpp"

using namespace std;
using namespace Unicorn::Utils;

using namespace Unicorn::Core;
using namespace Unicorn::Core::detail;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::detail;
using namespace Unicorn::Core::Symbolic::Expressions;

NamespaceImpl::NamespaceImpl(RemoteReference reference) :
	UniqueImpl(reference)
{
}

NamespaceImpl::NamespaceImpl(const Expressions::Expression &identifier) :
	UniqueImpl(RemoteObjectManager::GetInstance().GetNamespaceReference(identifier))
{
}

poly_any<Expression> NamespaceImpl::GetIdentifier() const
{
	// TODO: Implement.
}
