#include "Kros/Core/Context.hpp"
#include "Kros/Core/System.hpp"
#include "Kros/Core/Symbolic/Namespace.hpp"
#include "Kros/Core/Symbolic/detail/NamespaceImpl.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Utils::Text;

using namespace Kros::Core;
using namespace Kros::Core::Symbolic;
using namespace Kros::Core::Symbolic::detail;
using namespace Kros::Core::Symbolic::Expressions;

Namespace Namespace::GetRootNamespace()
{
	return Namespace(NamespaceImpl::GetRootNamespace());
}

Namespace::Namespace(const Expression &identifier)
{
	mImpl = NamespaceImpl::GetNamespace(identifier);
}

utf8 Namespace::to_string() const
{
	return "namespace("s + Context::GetCurrent()->GetDomain()->mRemoteObjects.GetReference(mImpl).to_string() + ")"s;
}

poly_any<Expression> Namespace::GetIdentifier() const
{
	return mImpl->GetIdentifier();
}
