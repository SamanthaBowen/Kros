#include "Unicorn/Core/Symbolic/Function.hpp"

#include "Unicorn/Core/Symbolic/detail/FunctionImpl.hpp"
#include "Unicorn/Core/Symbolic/detail/LocalFunctionImpl.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::detail;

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

Function::Function(function<SymbolicObject(SymbolicObject &&)> function) :
	mImpl(make_shared<LocalFunctionImpl>(move(function)))
{
}

SymbolicObject Function::operator()(SymbolicObject &&argument) const
{
	return (*mImpl)(move(argument));
}

utf8 Function::to_string() const
{
	return "function("s + CurrentContext::GetRemoteReference(mImpl).to_string() + ")"s;
}
