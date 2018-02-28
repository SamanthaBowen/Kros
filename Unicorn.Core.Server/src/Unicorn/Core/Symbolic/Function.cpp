#include "Unicorn/Core/Symbolic/Function.hpp"

#include "Unicorn/Core/Context.hpp"
#include "Unicorn/Core/Symbolic/detail/FunctionImpl.hpp"
#include "Unicorn/Core/Symbolic/detail/LocalFunctionImpl.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::detail;

Function::Function(function<SymbolicObject(SymbolicObject &&)> function) :
	mImpl(make_shared<LocalFunctionImpl>(move(function)))
{
}

utf8 Function::to_string() const
{
	return "function("s + Context::GetCurrent()->GetDomain()->mRemoteObjects.GetReference(mImpl).to_string() + ")"s;
}

SymbolicObject Function::operator()(SymbolicObject &&argument) const
{
	return (*mImpl)(move(argument));
}
