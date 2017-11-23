#include "Unicorn/Core/Symbolic/Function.hpp"
#include "Unicorn/Core/Symbolic/detail/FunctionImpl.hpp"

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

SymbolicObject Function::operator()(SymbolicObject &&argument) const
{
	return (*mImpl)(move(argument));
}

utf8 Function::to_string() const
{
	return "function("s + CurrentContext::GetRemoteReference(mImpl).to_string() + ")"s;
}
