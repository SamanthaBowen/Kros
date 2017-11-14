#include "Unicorn/Core/Symbolic/Namespace.hpp"
#include "Unicorn/Core/Symbolic/detail/NamespaceImpl.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;

namespace Unicorn
{
namespace Core
{
namespace CurrentContext
{
	RemoteReference GetRemoteReference(const std::shared_ptr<RemoteObject> &object);
}
}
}

utf8 Namespace::to_string() const
{
	return "namespace("s + CurrentContext::GetRemoteReference(mImpl).to_string() + ")"s;
}
