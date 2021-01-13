#include "NamespaceImpl.hpp"

#include "Kros/Core/Context.hpp"
#include "Kros/Core/detail/RemoteObjectManager.hpp"
#include "Kros/Core/Symbolic/Expressions/Access.hpp"

using namespace std;
using namespace Kros::Utils;

using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Symbolic;
using namespace Kros::Core::Symbolic::detail;
using namespace Kros::Core::Symbolic::Expressions;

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
