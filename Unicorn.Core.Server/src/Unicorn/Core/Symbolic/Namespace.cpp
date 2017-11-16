#include "Unicorn/Core/Context.hpp"
#include "Unicorn/Core/Symbolic/Namespace.hpp"
#include "Unicorn/Core/Symbolic/detail/NamespaceImpl.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;

utf8 Namespace::to_string() const
{
	return "namespace("s + Context::GetCurrent()->GetDomain()->mRemoteObjects.GetReference(mImpl).to_string() + ")"s;
}
