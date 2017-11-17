#include "Unicorn/Core/Context.hpp"
#include "Unicorn/Core/Symbolic/Namespace.hpp"
#include "Unicorn/Core/Symbolic/detail/NamespaceImpl.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::Expressions;

Namespace Namespace::GetRootNamespace()
{
	return CurrentContext::Evaluate<Namespace>(Root());
}

utf8 Namespace::to_string() const
{
	return "namespace("s + CurrentContext::GetRemoteReference(mImpl).to_string() + ")"s;
}
