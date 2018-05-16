#include "Unicorn/Core/Context.hpp"
#include "Unicorn/Core/Symbolic/Namespace.hpp"
#include "Unicorn/Core/Symbolic/detail/NamespaceImpl.hpp"

using namespace std;
using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::detail;
using namespace Unicorn::Core::Symbolic::Expressions;

namespace
{
	unordered_map<poly_any<Expression>, shared_ptr<NamespaceImpl>> gNamespaceImplsByIdentifier;
}

Namespace Namespace::GetRootNamespace()
{
	return Namespace(Root());
}

Namespace::Namespace(const Expression &identifier)
{
	if (gNamespaceImplsByIdentifier.count(identifier) > 0)
		mImpl = gNamespaceImplsByIdentifier.at(identifier);
	else
	{
		poly_any<Expression> identifierPoly = identifier;
		mImpl = shared_ptr<NamespaceImpl>(new NamespaceImpl(identifierPoly));
		gNamespaceImplsByIdentifier.emplace(move(identifierPoly), mImpl);
	}
}

utf8 Namespace::to_string() const
{
	return "namespace("s + CurrentContext::GetRemoteReference(mImpl).to_string() + ")"s;
}

poly_any<Expression> Namespace::GetIdentifier() const
{
	return mImpl->GetIdentifier();
}
